# ES8311 Audio Codec Library for Arduino

A comprehensive library for controlling the ES8311 audio codec chip via I2C. Supports audio playback, microphone input, and various configuration options.

## Features

- Volume control (0-100%)
- Sample rate configuration (8kHz to 96kHz)
- Bits per sample selection (16, 18, 20, 24, 32-bit)
- Microphone enable/disable
- Microphone gain control (0-7)
- Automatic clock configuration

## Hardware Connection
ES8311 Pin ESP32 Pin

SDA GPIO21 (default) or your SDA pin
SCL GPIO22 (default) or your SCL pin
MCLK GPIO0 (typically)
BCLK GPIO5 (typically)
LRCK GPIO25 (typically)
DIN GPIO26 (typically)
DOUT GPIO35 (typically)


## Installation

### PlatformIO
Add to your `platformio.ini`:

```ini
lib_deps = 
    https://github.com/yourusername/ES8311_Codec.git

```

### Arduino IDE
Download the ZIP file from GitHub

Sketch → Include Library → Add .ZIP Library

## Quick Start

```cpp

#include <ES8311.h>

ES8311 es8311;

void setup() {
    Serial.begin(115200);
    
    // Initialize ES8311 with default I2C pins (SDA=21, SCL=22)
    if (es8311.begin(21, 22, 400000)) {
        Serial.println("ES8311 initialized successfully");
        
        // Set volume to 50%
        es8311.setVolume(50);
        
        // Set sample rate to 48kHz
        es8311.setSampleRate(48000);
        
        // Enable microphone
        es8311.enableMicrophone(true);
    } else {
        Serial.println("ES8311 initialization failed");
    }
}

void loop() {
    // Your code here
}
```

## Examples
### Basic Audio Playback
See examples/BasicPlayback/BasicPlayback.ino for a simple playback example.

## Microphone Recording
See examples/MicrophoneTest/MicrophoneTest.ino for microphone input and gain control.

### Volume Control
See examples/VolumeControl/VolumeControl.ino for dynamic volume adjustment.

## API Reference

### Constructor

```cpp
ES8311(TwoWire *wire = &Wire)
```

### Methods

```cpp
bool begin(int32_t sda, int32_t scl, uint32_t frequency = 400000)
bool setVolume(uint8_t volume) - 0-100%
uint8_t getVolume()
bool setSampleRate(uint32_t sample_rate)
bool setBitsPerSample(uint8_t bps)
bool enableMicrophone(bool enable)
bool setMicrophoneGain(uint8_t gain) - 0-7
uint8_t getMicrophoneGain()
void readAllRegisters() - Debug: print all registers
```

## Supported Platforms
- ESP32
- ESP32-S2/S3
- ESP8266
- Other Arduino boards with I2C support

## License
GPL-3.0-or-later
