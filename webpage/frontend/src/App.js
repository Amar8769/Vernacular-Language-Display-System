import React, { useState } from "react";
import axios from "axios";

function App() {
  const [text, setText] = useState("");
  const [language, setLanguage] = useState("english");
  const [char, setChar] = useState("#");
  const [scaleW, setScaleW] = useState(1);
  const [scaleH, setScaleH] = useState(1);
  const [output, setOutput] = useState("");
  const [loading, setLoading] = useState(false);

  const generateOutput = async () => {
    setLoading(true);
    setOutput("");
    try {
      const res = await axios.post("http://localhost:5000/generate", {
        text,
        language,
        char,
        scale_w: scaleW,
        scale_h: scaleH,
      });
      setOutput(res.data.output);
    } catch (err) {
      console.error(err);
      setOutput("❌ Error generating output. See console for details.");
    }
    setLoading(false);
  };

  const downloadOutput = () => {
    if (!output) return;
    const blob = new Blob([output], { type: "text/plain" });
    const url = URL.createObjectURL(blob);
    const a = document.createElement("a");
    a.href = url;
    a.download = "output.txt";
    a.click();
    URL.revokeObjectURL(url);
  };

  return (
    <div style={{ padding: "20px", fontFamily: "monospace" }}>
      <h2>Matrix Display Generator</h2>

      <textarea
        rows={4}
        cols={50}
        placeholder="Enter your text here..."
        value={text}
        onChange={(e) => setText(e.target.value)}
      />
      <br />

      <label>
        Language:&nbsp;
        <select value={language} onChange={(e) => setLanguage(e.target.value)}>
          <option value="english">English</option>
          <option value="hindi">Hindi</option>
        </select>
      </label>
      <br />

      <label>
        Draw Character:&nbsp;
        <input
          type="text"
          maxLength={1}
          value={char}
          onChange={(e) => setChar(e.target.value)}
        />
      </label>
      <br />

      <label>
        Scale Width:&nbsp;
        <input
          type="number"
          min="1"
          value={scaleW}
          onChange={(e) => setScaleW(Number(e.target.value))}
        />
      </label>
      <br />

      <label>
        Scale Height:&nbsp;
        <input
          type="number"
          min="1"
          value={scaleH}
          onChange={(e) => setScaleH(Number(e.target.value))}
        />
      </label>
      <br />

      <button onClick={generateOutput} disabled={loading}>
        {loading ? "Generating..." : "Generate"}
      </button>

      <button
        onClick={downloadOutput}
        disabled={!output || loading}
        style={{ marginLeft: "10px" }}
      >
        Download
      </button>

      <br />
      <br />
      <h3>Output:</h3>
      <pre style={{ backgroundColor: "#000", color: "#0f0", padding: "10px" }}>
        {output || (loading ? "Processing..." : "Nothing yet.")}
      </pre>
    </div>
  );
}

export default App;
