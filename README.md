1. Project Summary
Guardian AI is an assistive system designed to support individuals who live alone by performing periodic safety check-ins using a combination of voice interaction, heart-rate classification, and automated alerting. The goal is to demonstrate how lightweight embedded machine learning can be applied to real-world health and safety monitoring scenarios.
The system integrates three core components:
1.	A simulated voice-command model producing responses such as “YES,” “NO,” “HELP,” and “NONE.”
2.	A TensorFlow Lite model that classifies heart-rate (BPM) values into four categories.
3.	An alerting mechanism that sends an email notification when concerning conditions are detected.
A prototype Fitbit OS simulation was also explored to visualize how Guardian AI could eventually run on a wearable device.
 
2. Repository Contents
File	Description
guardian_demo.cpp	Main C++ demo illustrating the end-to-end Guardian AI logic (voice input simulation, BPM classification, decision logic, and alert behavior).
guardian_demo	Compiled executable for the Guardian AI demo (if present).
bpm_infer.py	Python script used to run inference on the TFLite BPM model.
bpm_model.tflite	TensorFlow Lite heart-rate classifier trained in Google Colab.
send_email.py	Email alert script used by the system to notify a caregiver.
email_config.txt	Email credentials and recipient information for the alert system.
guardian_ai_bpm.ipynb	Google Colab notebook used to generate the BPM dataset, train the model, and convert it to TFLite.
README.md	Project description and documentation.
(uploaded separately) Guardian AI Slide Deck	PDF presentation summarizing goals, milestones, approach, and results.
 
3. System Overview
3.1 Voice Command Simulation
The system simulates the output of a lightweight voice-command classifier. The possible responses are:
•	YES – the user confirms they are okay
•	NO – the user indicates a potential issue
•	HELP – the user requests assistance
•	NONE – no response is detected
In a full deployment, this component would be replaced by a TinyML keyword-spotting model running on embedded hardware.
 
3.2 BPM Classification Model
A heart-rate (BPM) classifier was trained in Google Colab using a synthetic but realistic dataset. BPM values were assigned to one of four categories:
•	Low: < 60 bpm
•	Normal: 60–99 bpm
•	Elevated: 100–119 bpm
•	High: ≥120 bpm
A neural network model with two dense hidden layers was trained using Keras, then converted to TensorFlow Lite (bpm_model.tflite) for deployment in Ubuntu.
During training, the following normalization values were learned and must be applied during inference:
 
SCALER_MEAN = 86.73046513744721
SCALER_STD  = 28.495392593790736
LABELS = ["Elevated", "High", "Low", "Normal"]
The file bpm_infer.py loads the TFLite model, applies the correct normalization, and returns the predicted BPM category and confidence.
 
3.3 Decision Logic and Guardian Demo
The main Guardian AI logic is implemented in guardian_demo.cpp. The program:
1.	Simulates a voice-model output.
2.	Requests a BPM value from the user.
3.	Calls the BPM classifier to determine the heart-rate category.
4.	Combines the voice and BPM results into one of the following system statuses:
o	OK
o	UNCERTAIN
o	CHECK-IN NEEDED
o	EMERGENCY
5.	Prints the resulting status and indicates whether an alert would be sent.
This demo represents the core user-check-in workflow of Guardian AI.
 
3.4 Email Alert System
The alerting mechanism is handled by send_email.py, which sends an email using credentials stored in email_config.txt. When the system identifies a critical case (such as “HELP” or abnormal BPM combined with “NO” or “NONE”), it would call this script to notify a caregiver.
For safety and convenience during the demo, alerts can also be simulated instead of sent.
 
3.5 Fitbit OS Simulation (Supplemental Work)
A prototype user interface was explored using the Fitbit OS Simulator.
The goal was to envision how Guardian AI could run on a smartwatch and allow:
•	Quick check-ins (“Are you okay?”)
•	A one-button HELP request
•	Visualization of heart-rate categories
Although not the main focus of the final demo, this step illustrates how Guardian AI could extend into wearable technology.
 
4. Instructions for Running the System (Ubuntu / WSL)
4.1 Running the BPM Classifier
Activate the virtual environment if used:
 
source venv/bin/activate
Run the BPM inference script:
 
python3 bpm_infer.py
Enter BPM values when prompted.
 
4.2 Running the C++ Guardian Demo
If the compiled file guardian_demo is present:
 
./guardian_demo
Otherwise, compile it:
 
g++ guardian_demo.cpp -o guardian_demo
./guardian_demo
The program will walk through a simulated check-in, combining the voice response with BPM data and printing the final system status.
 
5. Key Learnings and Findings
•	Learned how to train, evaluate, and convert a machine-learning model to TensorFlow Lite for deployment.
•	Gained experience building a small multi-component system that integrates ML inference, decision logic, and alerting.
•	Understood the importance of maintaining consistent preprocessing between training and inference environments.
•	Improved familiarity with Ubuntu/WSL, GitHub version control, and organizing a multi-file project.
•	Explored how embedded AI can be extended into consumer wearable devices through a smartwatch prototype.

