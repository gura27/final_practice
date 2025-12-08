import sys
import smtplib
from email.mime.text import MIMEText

# ----------------- CONFIG: EDIT THESE 3 LINES -----------------
SENDER_EMAIL = "guadaluperamirez.gr51@gmail.com"          
SENDER_PASSWORD = "vtntwiyxogaxxzcu"     # app password (not your normal login)
RECIPIENT_EMAIL = "lupitaramirezch1@gmail.com"  
# --------------------------------------------------------------


def send_email(subject: str, body: str):
    """Send a simple text email."""
    msg = MIMEText(body)
    msg["Subject"] = subject
    msg["From"] = SENDER_EMAIL
    msg["To"] = RECIPIENT_EMAIL

    # This is set up for Gmail. If you use something else, change server/port.
    with smtplib.SMTP_SSL("smtp.gmail.com", 465) as server:
        server.login(SENDER_EMAIL, SENDER_PASSWORD)
        server.send_message(msg)
        print("Email sent successfully.")


if __name__ == "__main__":
    if len(sys.argv) < 3:
        print('Usage: python3 send_email.py "subject" "body"')
        sys.exit(1)

    subject = sys.argv[1]
    body = sys.argv[2]
    send_email(subject, body)

