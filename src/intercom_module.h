#ifndef INTERCOM_MODULE_H
#define INTERCOM_MODULE_H

#include <Arduino.h>
#include <stdint.h>

enum class IntercomResultCode : uint8_t {
    Ok,
    Fail,
    Timeout,
    Busy,
    InvalidResponse
};

struct IntercomResponse {
    IntercomResultCode code = IntercomResultCode::InvalidResponse;
    String request;
    String raw;
    bool has_value = false;
    float value = 0.0f;
};

class IntercomModule {
public:
    void begin(HardwareSerial &serial, uint32_t baud = 115200, uint32_t response_timeout_ms = 600);
    void tick(uint32_t now_ms);

    bool set_bypass_stop();
    bool set_bypass_close();
    bool set_bypass_open();
    bool set_supply_fan_percent(int percent);
    bool set_exhaust_fan_percent(int percent);

    bool request_resistor(uint8_t channel);
    bool request_tacho(uint8_t fan_index);
    bool request_sensor(uint8_t sensor_index);

    bool queue_raw(const String &command, bool expects_value);

    bool has_response() const;
    bool read_response(IntercomResponse &out_response);

    bool is_busy() const;
    uint8_t queued_count() const;

private:
    static constexpr uint8_t k_queue_size = 16;
    static constexpr uint32_t k_min_command_spacing_ms = 250; // max 4 commands per second
    static constexpr uint16_t k_max_line_length = 128; // laengere RX-Zeilen ohne \n werden verworfen (Schutz vor unbegrenztem Puffer)

    struct PendingCommand {
        String command;
        bool expects_value = false;
    };

    bool enqueue_command(const String &command, bool expects_value);
    bool dequeue_command(PendingCommand &out_command);
    void send_next_if_possible(uint32_t now_ms);
    void process_rx(uint32_t now_ms);
    void process_rx_line(const String &line, uint32_t now_ms);
    void publish_timeout_if_needed(uint32_t now_ms);
    void publish_response(IntercomResultCode code, const String &raw, bool has_value, float value);
    static int clamp_percent(int value);

    HardwareSerial *serial_ = nullptr;
    uint32_t response_timeout_ms_ = 600;

    PendingCommand queue_[k_queue_size];
    uint8_t queue_head_ = 0;
    uint8_t queue_tail_ = 0;
    uint8_t queue_count_ = 0;

    bool pending_active_ = false;
    PendingCommand pending_;
    uint32_t pending_sent_ms_ = 0;
    uint32_t last_command_sent_ms_ = 0;

    String rx_line_buffer_;
    bool rx_discard_line_ = false; // true, solange eine ueberlange Zeile bis zum naechsten \n verworfen wird

    bool response_available_ = false;
    IntercomResponse last_response_;
};

#endif
