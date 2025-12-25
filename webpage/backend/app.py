from flask import Flask, request, jsonify
from flask_cors import CORS
import subprocess
import os

app = Flask(__name__)
CORS(app)  # Enable CORS so frontend can access backend

@app.route('/generate', methods=['POST'])
def generate():
    data = request.json
    text = data.get('text', '')
    language = data.get('language', 'english')
    char = data.get('char', '#')  # default draw character
    scale_w = str(data.get('scale_w', 1))  # width scaling (as string)
    scale_h = str(data.get('scale_h', 1))  # height scaling

    try:
        # Build the command with optional parameters
        cmd = ["./dwp.exe", text, language, char, scale_w, scale_h]

        result = subprocess.run(
            cmd,
            check=True,
            stdout=subprocess.PIPE,
            stderr=subprocess.PIPE,
            text=True
        )

        # Read the output file
        with open("output.txt", "r", encoding="utf-8") as f:
            content = f.read()

        return jsonify({"output": content})

    except subprocess.CalledProcessError as e:
        return jsonify({
            "error": "C program failed",
            "details": e.stderr
        }), 500
    except Exception as e:
        return jsonify({"error": str(e)}), 500

if __name__ == '__main__':
    app.run(debug=True)
