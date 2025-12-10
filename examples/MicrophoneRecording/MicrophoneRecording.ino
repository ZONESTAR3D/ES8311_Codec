/**
 * ES8311 Microphone Recording Example
 * 
 * Demonstrates microphone recording with ES8311 codec.
 * Includes gain control and audio level monitoring.
 * 
 * Hardware Connections:
 * ES8311 SDA -> GPIO21
 * ES8311 SCL -> GPIO22
 * MIC_IN     -> ES8311 MIC input pins
 */

#include <ES8311.h>
#include <driver/i2s.h>

// I2S Configuration for recording
#define I2S_PORT         I2S_NUM_0
#define SAMPLE_RATE      16000
#define SAMPLE_BITS      32
#define DMA_BUF_LEN      1024
#define READ_LEN         (DMA_BUF_LEN / 8)

ES8311 codec;

// Buffer for audio samples
int32_t audio_buffer[READ_LEN];

void setupI2S() {
    Serial.println("Setting up I2S for recording...");
    
    i2s_config_t i2s_config = {
        .mode = (i2s_mode_t)(I2S_MODE_MASTER | I2S_MODE_RX),
        .sample_rate = SAMPLE_RATE,
        .bits_per_sample = I2S_BITS_PER_SAMPLE_32BIT,
        .channel_format = I2S_CHANNEL_FMT_ONLY_LEFT,
        .communication_format = I2S_COMM_FORMAT_I2S,
        .intr_alloc_flags = ESP_INTR_FLAG_LEVEL1,
        .dma_buf_count = 8,
        .dma_buf_len = DMA_BUF_LEN,
        .use_apll = false,
        .tx_desc_auto_clear = false,
        .fixed_mclk = 0
    };

    i2s_pin_config_t pin_config = {
        .bck_io_num = 5,      // BCLK
        .ws_io_num = 25,      // LRCK
        .data_out_num = I2S_PIN_NO_CHANGE,
        .data_in_num = 35     // DOUT from ES8311
    };

    // Install and start I2S driver
    ESP_ERROR_CHECK(i2s_driver_install(I2S_PORT, &i2s_config, 0, NULL));
    ESP_ERROR_CHECK(i2s_set_pin(I2S_PORT, &pin_config));
    
    Serial.println("I2S driver installed");
}

void setup() {
    Serial.begin(115200);
    delay(1000);
    
    Serial.println("ES8311 Microphone Recording Example");
    Serial.println("===================================");
    
    // Initialize codec
    if (codec.begin(21, 22)) {
        Serial.println("ES8311 initialized successfully");
        
        // Set sample rate
        codec.setSampleRate(SAMPLE_RATE);
        Serial.printf("Sample rate set to: %d Hz\n", SAMPLE_RATE);
        
        // Set bits per sample
        codec.setBitsPerSample(32);
        Serial.printf("Bits per sample: %d\n", 32);
        
        // Enable microphone
        codec.enableMicrophone(true);
        Serial.println("Microphone enabled");
        
        // Set microphone gain
        codec.setMicrophoneGain(3); // Medium gain
        Serial.printf("Microphone gain set to: %d\n", codec.getMicrophoneGain());
        
        // Initialize I2S
        setupI2S();
        
        // Start recording
        Serial.println("\nStarting recording...");
        Serial.println("Audio levels will be displayed as bars");
        Serial.println("Adjust gain with keys:");
        Serial.println("  '+' - Increase gain");
        Serial.println("  '-' - Decrease gain");
        Serial.println("  'r' - Read all registers");
        Serial.println("  's' - Stop recording");
        
    } else {
        Serial.println("Failed to initialize ES8311!");
        while (1) delay(1000);
    }
}

void readAudioBuffer() {
    size_t bytes_read = 0;
    
    // Read audio data from I2S
    i2s_read(I2S_PORT, audio_buffer, sizeof(audio_buffer), &bytes_read, portMAX_DELAY);
    
    if (bytes_read > 0) {
        int samples_read = bytes_read / sizeof(int32_t);
        
        // Calculate RMS (root mean square) for audio level
        long long sum_squares = 0;
        int32_t max_sample = 0;
        int32_t min_sample = 0;
        
        for (int i = 0; i < samples_read; i++) {
            int32_t sample = audio_buffer[i];
            sum_squares += (long long)sample * sample;
            
            if (sample > max_sample) max_sample = sample;
            if (sample < min_sample) min_sample = sample;
        }
        
        double rms = sqrt((double)sum_squares / samples_read);
        double rms_db = 20 * log10(rms / 2147483647.0); // Convert to dB
        
        // Display audio level as bar
        int bar_length = map(constrain(rms, 0, 1000000), 0, 1000000, 0, 50);
        
        Serial.print("Audio Level: [");
        for (int i = 0; i < 50; i++) {
            if (i < bar_length) {
                Serial.print("#");
            } else {
                Serial.print(" ");
            }
        }
        Serial.printf("] %.2f dB", rms_db);
        Serial.printf("  Peak: %d  Min: %d", max_sample, min_sample);
        Serial.println();
    }
}

void displayGainLevel() {
    uint8_t current_gain = codec.getMicrophoneGain();
    Serial.print("Current Gain: [");
    for (int i = 0; i < 7; i++) {
        if (i < current_gain) {
            Serial.print("█");
        } else {
            Serial.print("░");
        }
    }
    Serial.printf("] Level %d", current_gain);
    Serial.println();
}

void loop() {
    static unsigned long last_display = 0;
    static unsigned long last_gain_display = 0;
    
    // Read audio and display level every 100ms
    if (millis() - last_display > 100) {
        readAudioBuffer();
        last_display = millis();
    }
    
    // Display gain level every 2 seconds
    if (millis() - last_gain_display > 2000) {
        displayGainLevel();
        last_gain_display = millis();
    }
    
    // Handle keyboard input
    if (Serial.available() > 0) {
        char command = Serial.read();
        
        switch (command) {
            case '+':
                {
                    uint8_t current_gain = codec.getMicrophoneGain();
                    if (current_gain < 7) {
                        codec.setMicrophoneGain(current_gain + 1);
                        Serial.printf("Gain increased to: %d\n", codec.getMicrophoneGain());
                    }
                }
                break;
                
            case '-':
                {
                    uint8_t current_gain = codec.getMicrophoneGain();
                    if (current_gain > 0) {
                        codec.setMicrophoneGain(current_gain - 1);
                        Serial.printf("Gain decreased to: %d\n", codec.getMicrophoneGain());
                    }
                }
                break;
                
            case 'r':
            case 'R':
                Serial.println("\nReading all registers:");
                codec.readAllRegisters();
                break;
                
            case 's':
            case 'S':
                Serial.println("\nStopping recording...");
                codec.enableMicrophone(false);
                i2s_driver_uninstall(I2S_PORT);
                Serial.println("Recording stopped. Press reset to restart.");
                while (1) delay(1000);
                break;
                
            case '0':
            case '1':
            case '2':
            case '3':
            case '4':
            case '5':
            case '6':
            case '7':
                {
                    uint8_t new_gain = command - '0';
                    codec.setMicrophoneGain(new_gain);
                    Serial.printf("Gain set to: %d\n", new_gain);
                }
                break;
                
            default:
                Serial.println("\nAvailable commands:");
                Serial.println("  +    : Increase microphone gain");
                Serial.println("  -    : Decrease microphone gain");
                Serial.println("  0-7  : Set specific gain level");
                Serial.println("  r    : Read all registers");
                Serial.println("  s    : Stop recording");
                break;
        }
    }
}