#include "intercom_module.h"

#include <stdlib.h>

void IntercomModule::begin(HardwareSerial &serial, uint32_t baud, uint32_t response_timeout_ms)
{
    serial_ = &serial;
    response_timeout_ms_ = response_timeout_ms;

    queue_head_ = 0;
    queue_tail_ = 0;
    queue_count_ = 0;
    pending_active_ = false;
    pending_ = {};
    pending_sent_ms_ = 0;
    last_command_sent_ms_ = 0;
    rx_line_buffer_ = "";
    rx_line_buffer_.reserve(k_max_line_length);
    rx_discard_line_ = false;
    response_available_ = false;
    last_response_ = {};

    serial_->begin(baud);
}

void IntercomModule::tick(uint32_t now_ms)
{
    if (serial_ == nullptr) {
        return;
    }

    process_rx(now_ms);
    publish_timeout_if_needed(now_ms);
    send_next_if_possible(now_ms);
}

bool IntercomModule::set_bypass_stop()
{
    return enqueue_command("set drive 0 0", false);
}

bool IntercomModule::set_bypass_close()
{
    return enqueue_command("set drive 0 1", false);
}

bool IntercomModule::set_bypass_open()
{
    return enqueue_command("set drive 0 2", false);
}

bool IntercomModule::set_supply_fan_percent(int percent)
{
    String cmd = "set vent 0 ";
    cmd += String(clamp_percent(percent));
    return enqueue_command(cmd, false);
}

bool IntercomModule::set_exhaust_fan_percent(int percent)
{
    String cmd = "set vent 1 ";
    cmd += String(clamp_percent(percent));
    return enqueue_command(cmd, false);
}

bool IntercomModule::request_resistor(uint8_t channel)
{
    if (channel > 3) {
        return false;
    }

    String cmd = "get resistor ";
    cmd += String(channel);
    return enqueue_command(cmd, true);
}

bool IntercomModule::request_tacho(uint8_t fan_index)
{
    if (fan_index > 1) {
        return false;
    }

    String cmd = "get tacho ";
    cmd += String(fan_index);
    return enqueue_command(cmd, true);
}

bool IntercomModule::request_sensor(uint8_t sensor_index)
{
    if (sensor_index > 1) {
        return false;
    }

    String cmd = "get sensor ";
    cmd += String(sensor_index);
    return enqueue_command(cmd, true);
}

bool IntercomModule::queue_raw(const String &command, bool expects_value)
{
    if (command.length() == 0) {
        return false;
    }
    return enqueue_command(command, expects_value);
}

bool IntercomModule::has_response() const
{
    return response_available_;
}

bool IntercomModule::read_response(IntercomResponse &out_response)
{
    if (!response_available_) {
        return false;
    }

    out_response = last_response_;
    response_available_ = false;
    return true;
}

bool IntercomModule::is_busy() const
{
    return pending_active_ || (queue_count_ > 0);
}

uint8_t IntercomModule::queued_count() const
{
    return queue_count_;
}

bool IntercomModule::enqueue_command(const String &command, bool expects_value)
{
    if (queue_count_ >= k_queue_size) {
        last_response_.code = IntercomResultCode::Busy;
        last_response_.request = command;
        last_response_.raw = "QUEUE_FULL";
        last_response_.has_value = false;
        last_response_.value = 0.0f;
        response_available_ = true;
        return false;
    }

    queue_[queue_tail_].command = command;
    queue_[queue_tail_].expects_value = expects_value;
    queue_tail_ = static_cast<uint8_t>((queue_tail_ + 1) % k_queue_size);
    queue_count_++;
    return true;
}

bool IntercomModule::dequeue_command(PendingCommand &out_command)
{
    if (queue_count_ == 0) {
        return false;
    }

    out_command = queue_[queue_head_];
    queue_head_ = static_cast<uint8_t>((queue_head_ + 1) % k_queue_size);
    queue_count_--;
    return true;
}

void IntercomModule::send_next_if_possible(uint32_t now_ms)
{
    if (pending_active_ || queue_count_ == 0) {
        return;
    }

    if ((now_ms - last_command_sent_ms_) < k_min_command_spacing_ms) {
        return;
    }

    PendingCommand next;
    if (!dequeue_command(next)) {
        return;
    }

    serial_->println(next.command);
    pending_ = next;
    pending_active_ = true;
    pending_sent_ms_ = now_ms;
    last_command_sent_ms_ = now_ms;
}

void IntercomModule::process_rx(uint32_t now_ms)
{
    (void)now_ms;

    while (serial_->available() > 0) {
        char c = static_cast<char>(serial_->read());

        if (c == '\r') {
            continue;
        }

        if (c == '\n') {
            if (rx_discard_line_) {
                rx_discard_line_ = false;
            } else if (rx_line_buffer_.length() > 0) {
                process_rx_line(rx_line_buffer_, now_ms);
            }
            rx_line_buffer_ = "";
            continue;
        }

        if (rx_discard_line_) {
            continue;
        }

        if (rx_line_buffer_.length() >= k_max_line_length) {
            // Ueberlange Zeile (Rauschen/defektes Geraet) bis zum naechsten \n verwerfen.
            rx_discard_line_ = true;
            rx_line_buffer_ = "";
            continue;
        }

        rx_line_buffer_ += c;
    }
}

void IntercomModule::process_rx_line(const String &line, uint32_t now_ms)
{
    (void)now_ms;

    if (!pending_active_) {
        return;
    }

    if (!line.startsWith(pending_.command)) {
        return;
    }

    String suffix = line.substring(pending_.command.length());
    suffix.trim();

    if (suffix.equalsIgnoreCase("OK")) {
        publish_response(IntercomResultCode::Ok, line, false, 0.0f);
        pending_active_ = false;
        return;
    }

    if (suffix.equalsIgnoreCase("FAIL")) {
        publish_response(IntercomResultCode::Fail, line, false, 0.0f);
        pending_active_ = false;
        return;
    }

    char *endptr = nullptr;
    const char *suffix_cstr = suffix.c_str();
    float value = strtof(suffix_cstr, &endptr);
    bool parsed_number = (endptr != suffix_cstr) && (endptr != nullptr) && (*endptr == '\0');

    if (pending_.expects_value && parsed_number) {
        publish_response(IntercomResultCode::Ok, line, true, value);
    } else {
        publish_response(IntercomResultCode::InvalidResponse, line, false, 0.0f);
    }

    pending_active_ = false;
}

void IntercomModule::publish_timeout_if_needed(uint32_t now_ms)
{
    if (!pending_active_) {
        return;
    }

    if ((now_ms - pending_sent_ms_) <= response_timeout_ms_) {
        return;
    }

    publish_response(IntercomResultCode::Timeout, pending_.command + " TIMEOUT", false, 0.0f);
    pending_active_ = false;
}

void IntercomModule::publish_response(IntercomResultCode code, const String &raw, bool has_value, float value)
{
    last_response_.code = code;
    last_response_.request = pending_.command;
    last_response_.raw = raw;
    last_response_.has_value = has_value;
    last_response_.value = value;
    response_available_ = true;
}

int IntercomModule::clamp_percent(int value)
{
    if (value < 0) {
        return 0;
    }
    if (value > 100) {
        return 100;
    }
    return value;
}
