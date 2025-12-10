/**
 * ES8311 Microphone Test Example (Simplified)
 * 
 * Simple microphone test without I2S recording.
 * Tests microphone enable/disable and gain control.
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
    
    Serial.println("ES8311 Microphone Test");
    Serial.println("======================");
    
    // Initialize codec
    if (codec.begin(21, 22)) {
        Serial.println("ES8311 initialized successfully");
        
        // Test microphone functions
        Serial.println("\nTesting microphone functions...");
        
        // Test 1: Enable microphone
        Serial.print("Enabling microphone... ");
        if (codec.enableMicrophone(true)) {
            Serial.println("OK");
        } else {
            Serial.println("FAILED");
        }
        delay(1000);
        
        // Test 2: Set gain levels
        Serial.println("\nTesting gain levels (0-7):");
        for (int gain = 0; gain <= 7; gain++) {
            codec.setMicrophoneGain(gain);
            uint8_t readGain = codec.getMicrophoneGain();
            Serial.printf("  Set: %d, Read: %d - %s\n", 
                         gain, readGain, 
                         (gain == readGain) ? "OK" : "FAIL");
            delay(500);
        }
        
        // Test 3: Disable microphone
        Serial.print("\nDisabling microphone... ");
        if (codec.enableMicrophone(false)) {
            Serial.println("OK");
        } else {
            Serial.println("FAILED");
        }
        
        Serial.println("\nMicrophone test complete!");
        Serial.println("\nCommands:");
        Serial.println("  e    : Enable microphone");
        Serial.println("  d    : Disable microphone");
        Serial.println("  g X  : Set gain to X (0-7)");
        Serial.println("  r    : Read all registers");
        
    } else {
        Serial.println("Failed to initialize ES8311!");
        while (1) delay(1000);
    }
}

void loop() {
    if (Serial.available() > 0) {
        char command = Serial.read();
        
        switch (command) {
            case 'e':
            case 'E':
                codec.enableMicrophone(true);
                Serial.println("Microphone enabled");
                break;
                
            case 'd':
            case 'D':
                codec.enableMicrophone(false);
                Serial.println("Microphone disabled");
                break;
                
            case 'g':
            case 'G':
                {
                    // Wait for number input
                    while (!Serial.available()) delay(10);
                    char gainChar = Serial.read();
                    if (gainChar >= '0' && gainChar <= '7') {
                        uint8_t gain = gainChar - '0';
                        codec.setMicrophoneGain(gain);
                        Serial.printf("Gain set to: %d\n", gain);
                    }
                }
                break;
                
            case 'r':
            case 'R':
                Serial.println("\nReading all registers:");
                codec.readAllRegisters();
                break;
                
            default:
                Serial.println("\nCommands:");
                Serial.println("  e    : Enable microphone");
                Serial.println("  d    : Disable microphone");
                Serial.println("  g X  : Set gain to X (0-7)");
                Serial.println("  r    : Read all registers");
                break;
        }
    }
    
    delay(100);
}