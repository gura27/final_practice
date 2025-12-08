import numpy as np
import tensorflow as tf
import sys

# -------------------------------------------------
# CONFIG: VALUES FROM COLAB
# -------------------------------------------------

SCALER_MEAN = 86.73046513744721
SCALER_STD  = 28.495392593790736

# EXACT label order printed by Colab:
LABELS = ["Elevated", "High", "Low", "Normal"]
# -------------------------------------------------


def load_interpreter(model_path="bpm_model.tflite"):
    """Load the TFLite model."""
    interpreter = tf.lite.Interpreter(model_path=model_path)
    interpreter.allocate_tensors()
    return interpreter


def predict_bpm_status(interpreter, bpm_value: float):
    """
    Takes a BPM value, scales it the same way as in Colab,
    runs the TFLite model, and returns (label, confidence).
    """
    # Scale BPM exactly like in Colab: (bpm - mean) / std
    x_scaled = (bpm_value - SCALER_MEAN) / SCALER_STD
    x_scaled = np.array([[x_scaled]], dtype=np.float32)  # shape (1,1)

    input_details = interpreter.get_input_details()
    output_details = interpreter.get_output_details()

    interpreter.set_tensor(input_details[0]["index"], x_scaled)
    interpreter.invoke()

    output_data = interpreter.get_tensor(output_details[0]["index"])[0]
    class_idx = int(np.argmax(output_data))
    confidence = float(output_data[class_idx])

    if class_idx < len(LABELS):
        label = LABELS[class_idx]
    else:
        label = f"Class_{class_idx}"

    return label, confidence


def main():
    interpreter = load_interpreter("bpm_model.tflite")

    # ----- CLI one-shot mode: python3 bpm_infer.py 74 -----
    if len(sys.argv) == 2:
        try:
            bpm_val = float(sys.argv[1])
        except ValueError:
            print("ERROR invalid_bpm", 0.0)
            return
        label, conf = predict_bpm_status(interpreter, bpm_val)
        # Single-line, machine-friendly output: LABEL CONFIDENCE
        print(f"{label} {conf:.4f}")
        return

    # ----- Interactive demo mode -----
    print("=== BPM Status Demo ===")
    print("First, some example BPM values:\n")

    # Quick canned tests for your demo
    for bpm in [45, 72, 118, 140]:
        label, conf = predict_bpm_status(interpreter, bpm)
        print(f"BPM = {bpm:>3}  ->  {label:8s}  ({conf*100:5.1f}%)")

    print("\nNow you can type your own BPM values.")
    print("Type 'q' to quit.\n")

    while True:
        user_input = input("Enter BPM (or 'q' to quit): ").strip()
        if user_input.lower() == "q":
            break
        try:
            bpm_val = float(user_input)
            label, conf = predict_bpm_status(interpreter, bpm_val)
            print(f"BPM = {bpm_val:.1f}  ->  {label}  ({conf*100:.1f}%)\n")
        except ValueError:
            print("Please enter a number (like 75) or 'q' to quit.\n")


if __name__ == "__main__":
    main()
