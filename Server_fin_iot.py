from flask import Flask, request, render_template, jsonify
import mysql.connector

app = Flask(__name__)
last_code = "none"

db = mysql.connector.connect(
    host="localhost",
    user="root",
    password="",
    database="library_db",
    port=3306
)

# ---------- HOME ROUTE ----------
@app.route('/')
def home():
    return render_template("home.html")

# ---------- GENERATE CODE ROUTE ----------
@app.route('/last_code')
def get_last_code():
    global last_code
    temp = last_code
    last_code = "none"
    return temp     

# ---------- HARDWARE ROUTE ----------
@app.route('/hardware')
def hardware():
    global last_code
    code = request.args.get('code')

    if not code:
        return "Invalid Request"

    last_code = code

    cursor = db.cursor(dictionary=True)
    cursor.execute("SELECT * FROM registrations WHERE button_code=%s", (code,))
    result = cursor.fetchone()

    # 🔹 If Found
    if result:
        # If ESP8266 request → return JSON
        if request.args.get("device") == "esp":
            return jsonify({
                "status": "verified_successfully",
                "name": result["name"],
                "roll": result["roll"]
            })

        # Browser → render verified page
        return render_template("verified.html", code=code)

    # 🔹 If Not Found
    else:
        # ESP8266 → JSON not found
        if request.args.get("device") == "esp":
            return jsonify({
                "status": "not_found"
            })

        # Browser → show form
        return render_template("form.html", code=code)


# ---------- FORM SUBMIT ----------
@app.route('/submit', methods=['POST'])
def submit():

    name = request.form['name']
    roll = request.form['roll']
    mobile = request.form['mobile']
    code = request.form['button_code']

    cursor = db.cursor()

    sql = "INSERT INTO registrations (name, roll, mobile, button_code) VALUES (%s,%s,%s,%s)"
    values = (name, roll, mobile, code)

    cursor.execute(sql, values)
    db.commit()

    # After Registration

    # ESP request → JSON response
    if request.args.get("device") == "esp":
        return jsonify({
            "status": "verified_successfully",
            "name": name,
            "roll": roll
        })

    # Browser → render verified page
    return render_template("verified.html", code=code)


if __name__ == '__main__':
    app.run(host='0.0.0.0', port=5000)