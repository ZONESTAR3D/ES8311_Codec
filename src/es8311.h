#pragma once

#include <Arduino.h>
#include <Wire.h>

#define ES8311_ADDR              0x18        ///< Default I2C address
#define ES8311_DEFAULT_SAMPLE_RATE   48000   ///< Default sample rate
#define ES8311_DEFAULT_BITS_PER_SAMPLE 16    ///< Default bits per sample

/**
 * @brief Clock coefficient structure for ES8311 configuration
 */
struct ES8311CoeffDiv {
    uint32_t mclk;        ///< MCLK frequency
    uint32_t rate;        ///< Sample rate
    uint8_t pre_div;      ///< Pre-divider (1-8)
    uint8_t pre_multi;    ///< Pre-multiplier (0:1x, 1:2x, 2:4x, 3:8x)
    uint8_t adc_div;      ///< ADC clock divider
    uint8_t dac_div;      ///< DAC clock divider
    uint8_t fs_mode;      ///< Double/single speed (0: single, 1: double)
    uint8_t lrck_h;       ///< LRCK high divider
    uint8_t lrck_l;       ///< LRCK low divider
    uint8_t bclk_div;     ///< BCLK divider
    uint8_t adc_osr;      ///< ADC oversampling rate
    uint8_t dac_osr;      ///< DAC oversampling rate
};

/**
 * @brief ES8311 Audio Codec Class
 * 
 * Provides control interface for ES8311 audio codec via I2C.
 * Supports playback, recording, and configuration.
 */
class ES8311 {
public:
    /**
     * @brief Construct a new ES8311 object
     * @param wire Pointer to TwoWire instance (default: &Wire)
     */
    ES8311(TwoWire *wire = &Wire);
    
    /**
     * @brief Destroy the ES8311 object
     */
    ~ES8311();
    
    /**
     * @brief Initialize the ES8311 codec
     * @param sda I2C SDA pin
     * @param scl I2C SCL pin
     * @param frequency I2C frequency (default: 400000)
     * @return true if initialization successful
     * @return false if initialization failed
     */
    bool begin(int32_t sda, int32_t scl, uint32_t frequency = 400000);
    
    /**
     * @brief Initialize the ES8311 codec with predefined pins
     * @return true if initialization successful
     * @return false if initialization failed
     */
    bool begin();
    
    /**
     * @brief Set the playback volume
     * @param volume Volume level (0-100)
     * @return true if successful
     * @return false if failed
     */
    bool setVolume(uint8_t volume);
    
    /**
     * @brief Get the current volume level
     * @return uint8_t Volume level (0-100)
     */
    uint8_t getVolume();
    
    /**
     * @brief Set the sample rate
     * @param sample_rate Sample rate in Hz (8000-96000)
     * @return true if successful
     * @return false if failed
     */
    bool setSampleRate(uint32_t sample_rate);
    
    /**
     * @brief Set the bits per sample
     * @param bps Bits per sample (16, 18, 20, 24, 32)
     * @return true if successful
     * @return false if failed
     */
    bool setBitsPerSample(uint8_t bps);
    
    /**
     * @brief Enable or disable microphone input
     * @param enable true to enable, false to disable
     * @return true if successful
     * @return false if failed
     */
    bool enableMicrophone(bool enable);
    
    /**
     * @brief Set the microphone gain
     * @param gain Gain level (0-7)
     * @return true if successful
     * @return false if failed
     */
    bool setMicrophoneGain(uint8_t gain);
    
    /**
     * @brief Get the microphone gain
     * @return uint8_t Current gain level (0-7)
     */
    uint8_t getMicrophoneGain();
    
    /**
     * @brief Read all registers for debugging
     */
    void readAllRegisters();
    
    /**
     * @brief Check if device is connected
     * @return true if device responds
     * @return false if device not found
     */
    bool isConnected();
    
    /**
     * @brief Set I2C address (if different from default)
     * @param address I2C address
     */
    void setAddress(uint8_t address);
    
private:
    TwoWire *_wire;
    uint32_t _mclk_hz;
    uint8_t _address;
    
    int getCoeffIndex(uint32_t mclk, uint32_t rate);
    bool writeRegister(uint8_t reg, uint8_t val);
    uint8_t readRegister(uint8_t reg);
    
    // Disable copy constructor and assignment operator
    ES8311(const ES8311&) = delete;
    ES8311& operator=(const ES8311&) = delete;
};