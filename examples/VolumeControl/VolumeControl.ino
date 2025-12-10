/**
 * ES8311 Volume Control Example
 * 
 * Demonstrates advanced volume control features including:
 * - Smooth volume fading
 * - Preset volume levels
 * - Mute/unmute functionality
 * - Volume persistence (simulated)
 * 
 * Hardware Connections:
 * ES8311 SDA -> GPIO21
 * ES8311 SCL -> GPIO22
 * Audio Out  -> Speaker/Headphone
 */

#include <ES8311.h>
#include <Preferences.h>

ES8311 codec;
Preferences preferences;

// Volume presets
typedef struct {
    const char* name;
    uint8_t level;
} VolumePreset;

VolumePreset presets[] = {
    {"Silent", 0},
    {"Whisper", 10},
    {"Low", 25},
    {"Medium", 50},
    {"High", 75},
    {"Maximum", 100}
};

const int presetCount = sizeof(presets) / sizeof(presets[0]);
int currentPreset = 3; // Default: Medium

bool muted = false;
uint8_t volumeBeforeMute = 0;

// For smooth volume transitions
struct {
    uint8_t target;
    uint8_t current;
    unsigned long lastUpdate;
    bool active;
} fade = {0, 0, 0, false};

void setup() {
    Serial.begin(115200);
    delay(1000);
    
    Serial.println("ES8311 Advanced Volume Control Example");
    Serial.println("======================================");
    
    // Initialize codec
    if (codec.begin(21, 22)) {
        Serial.println("ES8311 initialized successfully");
        
        // Load saved volume from preferences (simulated)
        preferences.begin("es8311", false);
        uint8_t savedVolume = preferences.getUChar("volume", 50); // Default 50%
        preferences.end();
        
        // Set initial volume
        codec.setVolume(savedVolume);
        fade.current = savedVolume;
        
        Serial.printf("Initial volume loaded: %d%%\n", savedVolume);
        
        // Set audio quality
        codec.setSampleRate(48000);
        codec.setBitsPerSample(16);
        codec.enableMicrophone(false); // Disable mic for playback
        
        Serial.println("\nReady! Available commands:");
        Serial.println("  +    : Increase volume");
        Serial.println("  -    : Decrease volume");
        Serial.println("  m    : Toggle mute");
        Serial.println("  p    : Next preset");
        Serial.println("  f X  : Fade to X% (0-100)");
        Serial.println("  s    : Save current volume");
        Serial.println("  l    : Load saved volume");
        Serial.println("  d    : Display status");
        Serial.println("  v X  : Set volume to X%");
        
    } else {
        Serial.println("Failed to initialize ES8311!");
        while (1) delay(1000);
    }
}

void displayVolume() {
    uint8_t currentVolume = codec.getVolume();
    
    Serial.print("\nVolume: ");
    
    // Volume bar (50 characters)
    int barLength = map(currentVolume, 0, 100, 0, 50);
    Serial.print("[");
    for (int i = 0; i < 50; i++) {
        if (i < barLength) {
            Serial.print("█");
        } else {
            Serial.print("░");
        }
    }
    Serial.print("] ");
    
    // Numeric value
    Serial.printf("%3d%%", currentVolume);
    
    // Mute status
    if (muted) {
        Serial.print(" [MUTED]");
    }
    
    // Current preset
    Serial.printf("  Preset: %s\n", presets[currentPreset].name);
}

void fadeToVolume(uint8_t targetVolume, uint16_t duration = 1000) {
    if (targetVolume > 100) targetVolume = 100;
    
    fade.target = targetVolume;
    fade.active = true;
    fade.lastUpdate = millis();
    
    Serial.printf("Fading from %d%% to %d%% over %d ms\n", 
                  fade.current, fade.target, duration);
}

void updateFade() {
    if (!fade.active) return;
    
    unsigned long now = millis();
    if (now - fade.lastUpdate < 10) return; // Update every 10ms
    
    fade.lastUpdate = now;
    
    if (fade.current < fade.target) {
        fade.current++;
    } else if (fade.current > fade.target) {
        fade.current--;
    }
    
    // Apply volume (skip if muted)
    if (!muted) {
        codec.setVolume(fade.current);
    }
    
    // Check if fade is complete
    if (fade.current == fade.target) {
        fade.active = false;
        Serial.printf("Fade complete: %d%%\n", fade.current);
    }
}

void applyPreset(int presetIndex) {
    if (presetIndex < 0) presetIndex = presetCount - 1;
    if (presetIndex >= presetCount) presetIndex = 0;
    
    currentPreset = presetIndex;
    uint8_t targetVolume = presets[currentPreset].level;
    
    // If not muted, apply immediately
    if (!muted) {
        fadeToVolume(targetVolume, 500);
    } else {
        // If muted, just update the fade target
        fade.target = targetVolume;
        fade.current = targetVolume;
    }
    
    Serial.printf("Applied preset: %s (%d%%)\n", 
                  presets[currentPreset].name, targetVolume);
}

void toggleMute() {
    muted = !muted;
    
    if (muted) {
        // Store current volume before muting
        volumeBeforeMute = codec.getVolume();
        codec.setVolume(0);
        Serial.println("Audio muted");
    } else {
        // Restore volume
        codec.setVolume(volumeBeforeMute);
        fade.current = volumeBeforeMute;
        Serial.printf("Audio unmuted, volume restored to %d%%\n", volumeBeforeMute);
    }
}

void saveVolume() {
    uint8_t currentVolume = codec.getVolume();
    
    preferences.begin("es8311", false);
    preferences.putUChar("volume", currentVolume);
    preferences.end();
    
    Serial.printf("Volume saved: %d%%\n", currentVolume);
}

void loadVolume() {
    preferences.begin("es8311", false);
    uint8_t savedVolume = preferences.getUChar("volume", 50);
    preferences.end();
    
    if (!muted) {
        fadeToVolume(savedVolume, 300);
    } else {
        fade.target = savedVolume;
        fade.current = savedVolume;
    }
    
    Serial.printf("Volume loaded: %d%%\n", savedVolume);
}

void handleCommand(String command) {
    command.trim();
    
    if (command.length() == 0) return;
    
    char cmd = command.charAt(0);
    
    switch (cmd) {
        case '+':
            {
                uint8_t currentVolume = codec.getVolume();
                if (currentVolume < 100) {
                    uint8_t newVolume = min(currentVolume + 5, 100);
                    fadeToVolume(newVolume, 200);
                }
            }
            break;
            
        case '-':
            {
                uint8_t currentVolume = codec.getVolume();
                if (currentVolume > 0) {
                    uint8_t newVolume = max(currentVolume - 5, 0);
                    fadeToVolume(newVolume, 200);
                }
            }
            break;
            
        case 'm':
        case 'M':
            toggleMute();
            break;
            
        case 'p':
        case 'P':
            applyPreset(currentPreset + 1);
            break;
            
        case 'f':
        case 'F':
            {
                if (command.length() > 2) {
                    String value = command.substring(2);
                    uint8_t targetVolume = value.toInt();
                    fadeToVolume(targetVolume, 1000);
                }
            }
            break;
            
        case 's':
        case 'S':
            saveVolume();
            break;
            
        case 'l':
        case 'L':
            loadVolume();
            break;
            
        case 'd':
        case 'D':
            displayVolume();
            break;
            
        case 'v':
        case 'V':
            {
                if (command.length() > 2) {
                    String value = command.substring(2);
                    uint8_t targetVolume = value.toInt();
                    fadeToVolume(targetVolume, 0); // Instant change
                }
            }
            break;
            
        case '0':
        case '1':
        case '2':
        case '3':
        case '4':
        case '5':
        case '6':
        case '7':
        case '8':
        case '9':
            // Direct preset selection
            {
                int presetNum = cmd - '0';
                if (presetNum < presetCount) {
                    applyPreset(presetNum);
                }
            }
            break;
            
        default:
            Serial.println("\nAvailable commands:");
            Serial.println("  +    : Increase volume by 5%");
            Serial.println("  -    : Decrease volume by 5%");
            Serial.println("  m    : Toggle mute");
            Serial.println("  p    : Next preset");
            Serial.println("  f X  : Fade to X% (0-100)");
            Serial.println("  s    : Save current volume");
            Serial.println("  l    : Load saved volume");
            Serial.println("  d    : Display status");
            Serial.println("  v X  : Set volume to X%");
            Serial.println("  0-5  : Apply preset (0:Silent, 5:Maximum)");
            break;
    }
}

void loop() {
    static unsigned long lastDisplay = 0;
    
    // Update fade animation
    updateFade();
    
    // Display volume every 2 seconds
    if (millis() - lastDisplay > 2000) {
        displayVolume();
        lastDisplay = millis();
    }
    
    // Handle serial commands
    if (Serial.available() > 0) {
        String command = Serial.readStringUntil('\n');
        handleCommand(command);
    }
    
    // Demo mode: automatically cycle through presets every 10 seconds
    /*
    static unsigned long lastDemo = 0;
    if (millis() - lastDemo > 10000) {
        applyPreset((currentPreset + 1) % presetCount);
        lastDemo = millis();
    }
    */
    
    delay(10); // Small delay to prevent CPU hogging
}