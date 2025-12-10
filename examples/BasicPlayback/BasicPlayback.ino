/**
 * Basic ES8311 Audio Playback Example
 * 
 * Demonstrates basic initialization and volume control of ES8311 codec.
 * 
 * Hardware Connections:
 * ES8311 SDA -> GPIO21
 * ES8311 SCL -> GPIO22
 */

#include <ES8311.h>

ES8311 codec;

void setup() {
    Serial.begin(115200);
    delay(1000);
    
    Serial.println("ES8311 Basic Playback Example");
    Serial.println("=============================");
    
    // Initialize codec with default pins (21, 22 on ESP32)
    if (codec.begin(21, 22)) {
        Serial.println("ES8311 initialized successfully");
        
        // Set initial volume to 50%
        codec.setVolume(50);
        Serial.printf("Volume set to: %d%%\n", codec.getVolume());
        
        // Set sample rate to 48kHz
        codec.setSampleRate(48000);
        Serial.println("Sample rate set to 48kHz");
        
        // Disable microphone for playback only
        codec.enableMicrophone(false);
        Serial.println("Microphone disabled");
        
    } else {
        Serial.println("Failed to initialize ES8311!");
        while (1) delay(1000);
    }
}

void loop() {
    // Fade volume up and down
    for (int vol = 0; vol <= 100; vol += 10) {
        codec.setVolume(vol);
        Serial.printf("Volume: %d%%\n", vol);
        delay(500);
    }
    
    for (int vol = 100; vol >= 0; vol -= 10) {
        codec.setVolume(vol);
        Serial.printf("Volume: %d%%\n", vol);
        delay(500);
    }
    
    delay(2000);
}