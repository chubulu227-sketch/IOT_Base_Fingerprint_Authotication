# 🔐 IoT Based Fingerprint Enabled Smart Examination Authentication System

An **IoT-based smart authentication system** designed for examination centers.
Students verify their identity using **fingerprint authentication** before entering the exam hall.

If the fingerprint matches a registered student in the database, the **door opens automatically**.
If the fingerprint is not registered, **access is denied**.

All student records are stored in a **real-time cloud database** using a Python server.

---

# 📌 Project Overview

This system improves **security and automation in examination centers** by eliminating manual verification.

The authentication process works through an **IoT device connected to a server and database**.

Fingerprint → IoT Device → Flask Server → Database → Gate Control

---

# 🎯 Features

* 🔑 Fingerprint based authentication
* 🚪 Automatic door access control
* ☁️ Real-time cloud database storage
* 👨‍🎓 Student registration system
* 📟 LCD display for authentication messages
* 🔔 Buzzer and LED indicators
* 🌐 Web interface for registration
* 🔒 Secure examination hall entry

---

# ⚙️ System Architecture

```
Student
   ↓
Fingerprint Sensor
   ↓
ESP8266 IoT Device
   ↓
Flask Server
   ↓
MySQL Database
   ↓
Servo Motor Gate Control
```

---

# 🧰 Technologies Used

## Hardware

* ESP8266 (NodeMCU)
* R307 Fingerprint Sensor
* Servo Motor
* I2C LCD Display
* Buzzer
* LEDs
* WiFi Network

## Software

* Python Flask Server
* MySQL Database
* HTML / CSS Web Interface
* Arduino IDE Firmware

---

# 📂 Project Structure

```
IOT_Base_Fingerprint_Authentication
│
├── IoT_Fingerprint_smart_door.ino
├── Server_fin_iot.py
├── templates
│   ├── home.html
│   ├── form.html
│   └── verified.html
│
├── database.sql
└── README.md
```

---

# 🗄️ Database Structure

Database Name

```
library_db
```

Table

```
registrations
```

| Field       | Type      | Description         |
| ----------- | --------- | ------------------- |
| id          | INT       | Primary Key         |
| name        | VARCHAR   | Student Name        |
| roll        | VARCHAR   | Student Roll Number |
| mobile      | VARCHAR   | Student Mobile      |
| button_code | VARCHAR   | Fingerprint ID      |
| created_at  | TIMESTAMP | Registration Time   |

---

# 🔌 Hardware Connections

| Component      | Pin |
| -------------- | --- |
| Fingerprint RX | D5  |
| Fingerprint TX | D6  |
| Servo Motor    | D7  |
| Red LED        | D0  |
| Green LED      | D3  |
| Buzzer         | D4  |

---

# 🚀 How It Works

1. Student places finger on fingerprint sensor.

2. Sensor reads fingerprint ID.

3. ESP8266 sends the ID to Flask server via WiFi.

4. Server checks the MySQL database.

5. If the student exists:

   * LCD displays **Verified**
   * Green LED turns ON
   * Servo motor opens the gate.

6. If student not found:

   * LCD displays **Access Denied**
   * Red LED turns ON.

---

# 🌐 Web Interface

The system includes a web interface for:

* Student registration
* Fingerprint ID linking
* Verification confirmation
* Real-time authentication display

---

# ▶️ Running the Server

Install dependencies:

```
pip install flask mysql-connector-python
```

Run the server:

```
python Server_fin_iot.py
```

Server will run at:

```
http://localhost:5000
```

---

# 📡 IoT Communication

ESP8266 sends request:

```
/hardware?code=FINGERPRINT_ID&device=esp
```

Server response:

```
{
  "status": "verified_successfully",
  "name": "Student Name",
  "roll": "Roll Number"
}
```

---

# 📊 Applications

* Examination centers
* Smart classrooms
* Secure laboratories
* Attendance systems
* Smart campus security

---

# 🔮 Future Improvements

* Face recognition integration
* Cloud deployment
* Mobile application monitoring
* Admin dashboard
* Multi exam hall support

---

# 👨‍💻 Author

**Amit Sahu**

IoT & Embedded Systems Developer
Project: Smart Examination Authentication System
