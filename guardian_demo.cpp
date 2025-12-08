#include <iostream>
#include <string>
#include <random>
#include <thread>
#include <chrono>
#include <unistd.h>
#include <sys/wait.h>

// ---------- Model accuracy config (from ECEN4003 final) ----------
// Voice command models (YES/NO/HELP/NONE)
const double VOICE_MODEL1_VAL_ACC = 0.965;  // Model 1 – fully augmented
const double VOICE_MODEL2_VAL_ACC = 0.675;  // Model 2 – cropped dataset
const double VOICE_MODEL3_VAL_ACC = 0.955;  // Model 3 – lightly augmented

// For this demo, we are using Model 1 for the voice detection:
const double VOICE_MODEL_DEMO_ACC = VOICE_MODEL1_VAL_ACC;

// ---------- Random helpers ----------
std::mt19937& rng() {
    static std::random_device rd;
    static std::mt19937 gen(rd());
    return gen;
}

double randomConfidence() {
    // Random confidence between 88% and 99%
    std::uniform_real_distribution<double> dist(0.88, 0.99);
    return dist(rng());
}

// ---------- Real email function: uses Python script ----------
// Uses fork/execvp to bypass shell entirely (works on all Unix-like systems)
void sendEmail(const std::string& subject, const std::string& body) {
    using namespace std::chrono_literals;

    std::cout << "\n--- SENDING EMAIL ---\n";
    std::cout << "Subject: " << subject << "\n";
    std::cout << "Body:\n" << body << "\n";
    std::cout << "---------------------\n";

    // Fork a child process
    pid_t pid = fork();
    if (pid == -1) {
        std::cerr << "Failed to fork process.\n";
        return;
    }

    if (pid == 0) {
        // Child process: execute python3 directly without shell interpretation
        // Create const char* versions of the arguments
        const char* args[] = {
            "python3",
            "send_email.py",
            subject.c_str(),
            body.c_str(),
            nullptr  // Must null-terminate the array
        };

        // Execute python3 with the arguments
        execvp("python3", const_cast<char* const*>(args));

        // If execvp returns, it failed
        std::cerr << "Failed to execute python3. Make sure Python 3 is installed.\n";
        exit(1);
    } else {
        // Parent process: wait for child to complete
        int status;
        waitpid(pid, &status, 0);

        if (WIFEXITED(status) && WEXITSTATUS(status) == 0) {
            std::cout << "Email sent.\n";
        } else {
            std::cout << "Email sending failed – check send_email.py.\n";
        }
    }

    // Small pause so emails are spaced out
    std::this_thread::sleep_for(5s);
}

// ---------- Simulated audio classification ----------
enum class AudioResponse {
    YES,
    NO,
    HELP,
    NO_RESPONSE
};

AudioResponse simulateAudioResponse() {
    std::uniform_int_distribution<int> dist(0, 3);
    int r = dist(rng());
    switch (r) {
        case 0: return AudioResponse::YES;
        case 1: return AudioResponse::NO;
        case 2: return AudioResponse::HELP;
        default: return AudioResponse::NO_RESPONSE;
    }
}

std::string audioResponseToString(AudioResponse r) {
    switch (r) {
        case AudioResponse::YES:         return "YES";
        case AudioResponse::NO:          return "NO";
        case AudioResponse::HELP:        return "HELP";
        case AudioResponse::NO_RESPONSE: return "NO RESPONSE";
    }
    return "UNKNOWN";
}

// ---------- Heart-rate categorization ----------
enum class HeartStatus {
    NORMAL,
    LOW,
    ELEVATED,
    NO_HEARTBEAT
};

struct HeartReading {
    int bpm;
    HeartStatus status;
};

// For the demo: fixed BPM you can change before compiling
HeartReading simulateHeartRate() {
    // 👇 Change this one value depending on what you want to show:
    const int DEMO_BPM = 74;
    // 40 = LOW, 74 = NORMAL, 118 = ELEVATED, 0 = NO_HEARTBEAT

    HeartReading reading;
    reading.bpm = DEMO_BPM;

    if (DEMO_BPM == 0) {
        reading.status = HeartStatus::NO_HEARTBEAT;
    } else if (DEMO_BPM < 60) {
        reading.status = HeartStatus::LOW;
    } else if (DEMO_BPM <= 100) {
        reading.status = HeartStatus::NORMAL;
    } else {
        reading.status = HeartStatus::ELEVATED;
    }

    return reading;
}

std::string heartStatusToString(HeartStatus s) {
    switch (s) {
        case HeartStatus::NORMAL:       return "NORMAL";
        case HeartStatus::LOW:          return "LOW";
        case HeartStatus::ELEVATED:     return "ELEVATED";
        case HeartStatus::NO_HEARTBEAT: return "NO HEARTBEAT DETECTED";
    }
    return "UNKNOWN";
}

// ---------- Main demo flow ----------
int main() {
    using namespace std::chrono_literals;

    std::cout << "============================\n";
    std::cout << "        Guardian AI         \n";
    std::cout << "   Voice + Email + BPM      \n";
    std::cout << "============================\n\n";

    // ------------------------------------------------------------
    // 1) First prompt (~8am) – Voice check-in
    // ------------------------------------------------------------
    std::cout << "[08:00] Guardian AI: Good morning! Are you feeling well today?\n";
    std::cout << "Processing short audio response with TinyML voice model...\n";

    AudioResponse resp = simulateAudioResponse();
    double conf = randomConfidence();

    std::cout << "Detected voice command: " << audioResponseToString(resp) << "\n";
    std::cout << "Voice model: Model 1 (fully augmented yes/no/help), "
              << "validation accuracy ≈ "
              << static_cast<int>(VOICE_MODEL_DEMO_ACC * 100 + 0.5)
              << "%.\n";
    std::cout << "Prediction confidence for this sample: "
              << static_cast<int>(conf * 100)
              << "%.\n";
    std::cout << "Voice model comparison : "
              << "Model 1 ≈ " << static_cast<int>(VOICE_MODEL1_VAL_ACC * 100 + 0.5) << "%, "
              << "Model 2 ≈ " << static_cast<int>(VOICE_MODEL2_VAL_ACC * 100 + 0.5) << "%, "
              << "Model 3 ≈ " << static_cast<int>(VOICE_MODEL3_VAL_ACC * 100 + 0.5) << "%.\n";

    // Small pause after audio processing
    std::this_thread::sleep_for(3s);

    // Common voice-model summary line for emails
    std::string voice_summary =
        "Voice model summary (from confusion matrices):\n"
        "  • Model 1 (fully augmented) – validation accuracy ≈ " +
        std::to_string(static_cast<int>(VOICE_MODEL1_VAL_ACC * 100 + 0.5)) + "%\n" +
        "  • Model 2 (cropped dataset) – validation accuracy ≈ " +
        std::to_string(static_cast<int>(VOICE_MODEL2_VAL_ACC * 100 + 0.5)) + "%\n" +
        "  • Model 3 (lightly augmented) – validation accuracy ≈ " +
        std::to_string(static_cast<int>(VOICE_MODEL3_VAL_ACC * 100 + 0.5)) + "%\n";

    // Send email based on voice classification
    if (resp == AudioResponse::YES) {
        sendEmail(
            "Daily check-in – patient doing well",
            "8:00 AM check-in:\n"
            "Detected voice response: YES (patient reports feeling okay).\n"
            "Detection reliability (Model 1 validation): ≈ " +
            std::to_string(static_cast<int>(VOICE_MODEL_DEMO_ACC * 100 + 0.5)) + "%.\n"
            "Prediction confidence for this sample: " +
            std::to_string(static_cast<int>(conf * 100)) + "%.\n\n" +
            voice_summary
        );
    } else if (resp == AudioResponse::NO) {
        sendEmail(
            "Daily check-in – patient may not feel well",
            "8:00 AM check-in:\n"
            "Detected voice response: NO (patient may not be feeling well).\n"
            "Detection reliability (Model 1 validation): ≈ " +
            std::to_string(static_cast<int>(VOICE_MODEL_DEMO_ACC * 100 + 0.5)) + "%.\n"
            "Prediction confidence for this sample: " +
            std::to_string(static_cast<int>(conf * 100)) + "%.\n\n" +
            voice_summary
        );
    } else if (resp == AudioResponse::HELP) {
        sendEmail(
            "ALERT – patient requested HELP",
            "8:00 AM check-in:\n"
            "Detected voice response: HELP (patient requested assistance).\n"
            "Detection reliability (Model 1 validation): ≈ " +
            std::to_string(static_cast<int>(VOICE_MODEL_DEMO_ACC * 100 + 0.5)) + "%.\n"
            "Prediction confidence for this sample: " +
            std::to_string(static_cast<int>(conf * 100)) + "%.\n\n" +
            voice_summary
        );
    } else { // NO_RESPONSE
        sendEmail(
            "Alert – no response from patient",
            "8:00 AM check-in:\n"
            "Detected voice response: NO RESPONSE.\n"
            "Detection reliability (Model 1 validation): ≈ " +
            std::to_string(static_cast<int>(VOICE_MODEL_DEMO_ACC * 100 + 0.5)) + "%.\n"
            "Prediction confidence for this sample: " +
            std::to_string(static_cast<int>(conf * 100)) + "%.\n\n" +
            voice_summary
        );
    }

    // ------------------------------------------------------------
    // 2) Second prompt (~11am) – Medication reminder
    // ------------------------------------------------------------
    std::cout << "[11:00] Guardian AI: Reminder to take your medication.\n";
    std::cout << "This reminder does not require a voice response; it is logged and emailed.\n";

    sendEmail(
        "Medication reminder delivered",
        "11:00 AM medication reminder:\n"
        "Guardian AI reminded the patient to take their daily medication.\n"
        "This reminder is recorded and shared with caregivers.\n"
    );
    

    // ------------------------------------------------------------
    // 3) Heart-rate check (~1pm)
    // ------------------------------------------------------------
    HeartReading hr = simulateHeartRate();
    std::cout << "[13:00] Guardian AI: Checking heart-rate status...\n";
    std::cout << "BPM detected as: " << hr.bpm
              << " bpm (" << heartStatusToString(hr.status) << ")\n";
    std::cout << "Detection reliability for this reading: 100%.\n";
    std::cout << "Confidence for this reading: 100%.\n";

    if (hr.status == HeartStatus::NORMAL) {
        sendEmail(
            "Heart status – patient in good health",
            "1:00 PM heart check:\n"
            "BPM detected as: " + std::to_string(hr.bpm) + " bpm (NORMAL range).\n"
            "Detection reliability for this reading: 100%.\n"
            "Confidence for this reading: 100%.\n"
        );
    } else if (hr.status == HeartStatus::ELEVATED) {
        sendEmail(
            "Heart status – nurse monitoring (elevated BPM)",
            "1:00 PM heart check:\n"
            "BPM detected as: " + std::to_string(hr.bpm) + " bpm (ELEVATED for resting state).\n"
            "Nurse is monitoring the patient.\n"
            "Detection reliability for this reading: 100%.\n"
            "Confidence for this reading: 100%.\n"
        );
    } else if (hr.status == HeartStatus::LOW) {
        sendEmail(
            "Heart status – nurse monitoring (low BPM)",
            "1:00 PM heart check:\n"
            "BPM detected as: " + std::to_string(hr.bpm) + " bpm (LOW for this age group).\n"
            "Nurse is checking the patient.\n"
            "Detection reliability for this reading: 100%.\n"
            "Confidence for this reading: 100%.\n"
        );
    } else { // NO_HEARTBEAT
        std::cout << "\n[Guardian AI] WARNING: No heartbeat detected.\n";
        std::cout << "Device prompt: ALERT – No heartbeat detected. "
                     "Tap the screen twice if you are okay.\n";

        std::uniform_int_distribution<int> tapDist(0, 1);
        bool doubleTap = (tapDist(rng()) == 1);

        if (doubleTap) {
            std::cout << "Device: Double-tap detected. Patient indicates they are okay.\n";
            sendEmail(
                "No heartbeat reading – patient confirmed okay",
                "1:00 PM heart check:\n"
                "Initial reading: NO HEARTBEAT detected.\n"
                "Patient confirmed wellbeing via double-tap.\n"
                "Detection reliability for this reading: 100%.\n"
                "Confidence for this reading: 100%.\n"
            );
        } else {
            std::cout << "Device: No tap detected.\n";
            sendEmail(
                "EMERGENCY – no heartbeat and no response",
                "1:00 PM heart check:\n"
                "NO HEARTBEAT detected and no patient response.\n"
                "Nurse is assisting the patient.\n"
                "Detection reliability for this reading: 100%.\n"
                "Confidence for this reading: 100%.\n"
            );
        }
    }

    std::cout << "Demo complete.\n";
    return 0;
}
