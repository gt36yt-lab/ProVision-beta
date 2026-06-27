// html.h

const char index_html[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="en">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>ProVision</title>
    <script src="https://cdn.jsdelivr.net/npm/@mediapipe/hands"></script>
    <script src="https://cdn.jsdelivr.net/npm/@tensorflow/tfjs-core"></script>
    <script src="https://cdn.jsdelivr.net/npm/@tensorflow/tfjs-backend-webgl"></script>
    <script src="https://cdn.jsdelivr.net/npm/chart.js"></script>
    <link href="https://fonts.googleapis.com/css2?family=Poppins:wght@500;600&display=swap" rel="stylesheet">
    <link rel="stylesheet" href="https://cdn.jsdelivr.net/npm/bootstrap-icons@1.11.3/font/bootstrap-icons.css">
    <style>
        * { margin: 0; padding: 0; box-sizing: border-box; }
        body {
            font-family: 'Poppins', sans-serif;
            background-color: #4A3F52;
            color: #fff;
            height: 100vh;
            display: flex;
            flex-direction: row;
        }
        .sidebar {
            width: 220px;
            height: 100vh;
            background: #4A3F52;
            color: #fff;
            display: flex;
            flex-direction: column;
            align-items: center;
            padding: 20px 10px;
            box-sizing: border-box;
            font-family: 'Poppins', sans-serif;
            position: fixed;
            left: 0;
            top: 0;
            z-index: 101;
        }
        .logo {
            text-align: center;
            margin-bottom: 30px;
        }
        .logo img {
            width: 190px;
        }
        .section-title {
            font-size: 12px;
            font-weight: 600;
            letter-spacing: 1px;
            margin-bottom: 15px;
            text-transform: uppercase;
        }
        .camera-list {
            width: 100%;
            flex: 1;
            overflow-y: auto;
            margin-bottom: 10px;
        }
        .camera-item {
            display: flex;
            align-items: center;
            justify-content: space-between;
            background: #5b4d64;
            border-radius: 6px;
            padding: 6px 10px;
            margin-bottom: 12px;
            font-size: 13px;
            cursor: pointer;
        }
        .camera-item.selected {
            background: #7c6a8a;
            font-weight: bold;
        }
        .camera-item span {
            flex: 1;
        }
        .camera-item button {
            background: none;
            border: none;
            color: #fff;
            cursor: pointer;
            margin-left: 5px;
            font-size: 14px;
            font-family: 'Poppins', sans-serif;
        }
        .camera-item button:hover {
            color: #d1b3ff;
        }
        .input-group {
            width: 100%;
            display: flex;
            flex-direction: column;
            margin-top: auto;
            margin-bottom: 10px;
        }
        .sidebar input {
            width: 100%;
            box-sizing: border-box;
            padding: 8px 10px;
            margin-bottom: 8px;
            border: none;
            border-radius: 6px;
            background: #6a5b74;
            color: #fff;
            font-size: 12px;
            font-family: 'Poppins', sans-serif;
        }
        .sidebar input::placeholder {
            color: #c7c0cc;
        }
        .add-btn {
            width: 100%;
            padding: 8px 10px;
            background: transparent;
            border: 1px solid #fff;
            border-radius: 6px;
            color: #fff;
            font-size: 12px;
            cursor: pointer;
            transition: 0.3s;
            box-sizing: border-box;
            font-family: 'Poppins', sans-serif;
        }
        .add-btn:hover {
            background: #fff;
            color: #4A3F52;
        }
        .main-content {
            flex: 1;
            margin-left: 220px;
            display: flex;
            flex-direction: column;
            justify-content: flex-end;
            min-height: 100vh;
            position: relative;
        }
        .maintab {
            width: 100vw;
            min-height: 100vh;
            background: #231f24;
            justify-content: left;
            align-items: flex-start;
            position: relative;
            z-index: 10;
            border-bottom-left-radius: 20px;
            border-bottom-right-radius: 20px;
            transition: background 0.2s;
        }
        .main-container {
            display: flex;
            flex-wrap: wrap;
            gap: 20px;
            justify-content: center;
            align-items: flex-start;
            margin-top: 30px;
            width: 100vw;
        }
 .embedcam {
        width: 250px;
        height: 250px;
        left: 230px;
        top: 10px;
        justify-content: center;
        align-items: center;
        position: fixed;
        background-color: rgb(107, 90, 109);
        border-radius: 12px;
        overflow: hidden; /* Add this to prevent overflow */
    }
    #video {
        width: 100%;
        height: 100%;
        object-fit: cover;
        position: absolute;
        top: 0;
        left: 0;
        border-radius: 12px;
        display: block; /* Ensure video is always visible */
        z-index: 1;     /* Set video below canvas */
    }
    #handCanvas {
        position: absolute;
        top: 0;
        left: 0;
        width: 100%;
        height: 100%;
        z-index: 2;     /* Set canvas above video */
        pointer-events: none;
        border-radius: 12px;
        background: transparent; /* Make canvas transparent */
    }
        .warning {
            color: red;
            font-size: 18px;
            margin-top: 10px;
            position: absolute;
            top: 10px;
            left: 50%;
            transform: translateX(-50%);
            z-index: 3;
        }
        .embedchart {
            width: 400px;
            height: 250px;
            display: flex;
            justify-content: center;
            align-items: center;
            position: fixed;
            top: 10px;
            left: 490px;
            background-color: rgb(107, 90, 109);
            border-radius: 12px;
        }
        .embedgraph {
            width: 585px;
            height: 250px;
            display: flex;
            justify-content: center;
            align-items: center;
            position: fixed;
            top: 10px;
            left: 900px;
            background-color: rgb(107, 90, 109);
            border-radius: 12px;
        }
        .embedlogs {
            background-color: rgb(107, 90, 109);
            color: white;
            padding: 10px;
            border-radius: 12px;
            height: 300px;
            width: 600px;
            position: fixed;
            top: 280px;
            left: 230px;
            overflow-y: auto;
            font-family: 'Poppins', sans-serif;
        }
        #logsContainer {
            max-height: 100%;
            overflow-y: auto;
        }
        .embedhistory {
            background-color: rgb(107, 90, 109);
            color: white;
            padding: 10px;
            border-radius: 12px;
            position: fixed;
            top: 280px;
            left : 840px;
            height: 300px;
            width: 650px;
            overflow-y: auto;
            display: flex;
            flex-direction: column;
        }
        #snapshotDropdown {
            margin-bottom: 10px;
            padding: 5px;
            width: 100%;
        }
        #snapshotView {
            flex-grow: 1;
            background: black;
            display: flex;
            justify-content: center;
            align-items: center;
            height: 100%;
        }
        #snapshotImage {
            width: 100%;
            height: 90%;
            object-fit: contain;
        }
        .bottom-bar {
            position: fixed;
            left: 220px;
            bottom: 0;
            width: calc(100% - 220px);
            background:#4A3F52;
            color: white;
            display: flex;
            flex-direction: row;
            align-items: flex-start;
            padding: 15px;
            margin-bottom: 0;
            z-index: 100;
            min-height: 120px;
            box-sizing: border-box;
        }
        .left-section {
            display: flex;
            flex-direction: column;
            flex: 1;
            align-self: flex-start;
        }
        .patient-info {
            font-size: 17px;
            line-height: 1.8;
            align-self: flex-start;
            width: 70%;
            min-width: 500px; 
            max-width: 900px;
            box-sizing: border-box;
            display: block;
            white-space: normal;
        }
        .patient-info strong {
            font-weight: 600;
        }
        .patient-info input {
            background: transparent;
            border: none;
            border-bottom: 2px solid #fff;
            color: #fff;
            font-size: 20px;
            margin-right: 15px;
            outline: none;
            width: auto;
            font-family: 'Poppins', sans-serif;
        }
        .date-time-bar {
            font-size: 18px;
            margin-top: 40px;
            margin-bottom: 5px;
            align-self: flex-start;
        }
        .activity-section {
            width: 520px;
            min-width: 520px;
            max-width: 700px;
            height: auto;
            text-align: center;
            font-size: 10px;
            margin-right: 300px;
            margin-left: 100px;
            align-self: flex-start;
            justify-content: center;
            position: relative;
        }
        .chart-title {
            font-weight: 600;
            font-size: 16px;
        }
        .chart-title span {
            font-weight: 400;
            font-size: 14px;
        }
        .chart-bars {
            display: flex;
            justify-content: center;
            margin: 12px 0 20px;
            flex-wrap: nowrap;
            width: 100%;
        }
        .bar {
            width: 15px;
            height: 20px;
            background: #888;
            border-radius: 5px;
            margin: 0 3px;
        }
        .noactivity { background: #888; }
        .legend {
            text-align: left;
            display: grid;
            grid-template-columns: 1fr 1fr 1fr;
            gap: 4px 10px;
            justify-content: center;
            font-size: 10px;
            max-width: 520px;
            margin: 0 auto;
            padding: 0;
        }
        .legend-item {
            display: flex;
            align-items: center;
            min-width: 0;
            overflow: hidden;
        }
        .legend-box {
            width: 13px;
            height: 13px;
            border-radius: 3px;
            margin-right: 5px;
            flex-shrink: 0;
        }
        .legend-item span, .legend-item div {
            font-size: 10px;
            white-space: normal; /* allow wrapping */
            overflow: visible;    /* show full text */
            text-overflow: unset;
            max-width: none;      /* remove max-width */
            word-break: break-word; /* wrap long words */
        }
        .right-section {
            display: flex;
            flex-direction: column;
            align-items: flex-end;
            justify-content: flex-end;
            position: absolute;
            right: 40px;
            bottom: 10px;
            z-index: 102;
        }
        .right-icons {
            display: flex;
            gap: 12px;
            margin-bottom: 10px;
        }
        .right-icons i {
            font-size: 22px;
            cursor: pointer;
        }
        .modal-bg {
            position: fixed;
            top: 0; left: 0; right: 0; bottom: 0;
            background: rgba(0,0,0,0.5);
            z-index: 9999;
            display: none;
            align-items: center;
            justify-content: center;
        }
        .modal {
            background: #fff;
            color: #231f24;
            padding: 30px 20px;
            border-radius: 10px;
            min-width: 300px;
            position: relative;
        }
        .modal-content label {
            display: block;
            margin-bottom: 10px;
        }
        .modal-content input {
            width: 80%;
            padding: 5px;
            margin-left: 10px;
            font-size: 18px;
        }
        .close {
            position: absolute;
            top: 10px;
            right: 15px;
            font-size: 28px;
            cursor: pointer;
        }
        .save-btn {
            margin-top: 10px;
            padding: 8px 20px;
            background: #4A3F52;
            color: #fff;
            border: none;
            border-radius: 6px;
            font-size: 16px;
            cursor: pointer;
        }
        .save-btn:hover {
            background: #7c6a8a;
        }
        /* Eye button style */
        #toggleViewBtn {
            position: absolute;
            top: 10px;
            right: 10px;
            background: rgba(0,0,0,0.3);
            border: none;
            border-radius: 50%;
            width: 40px;
            height: 40px;
            display: flex;
            align-items: center;
            justify-content: center;
            z-index: 20;
            cursor: pointer;
        }
        #toggleViewBtn i {
            font-size: 22px;
            color: white;
        }
    </style>
</head>
<body>
    <!-- Sidebar -->
    <div class="sidebar">
        <div class="logo">
            <img src="C:\Users\EJ\Desktop\DOSTRICE2025\PROVISIONWEBSITE\ProVision Website\LOGO.png" alt="ProVision Logo">
        </div>
        <div class="section-title">Cameras</div>
        <div class="camera-list" id="cameraList">
    <!-- No camera-item by default -->
</div>
        <div class="input-group">
            <input type="text" id="cameraName" placeholder="Name">
            <input type="text" id="cameraIP" placeholder="IP Address">
            <button class="add-btn" onclick="addCamera()">+ Add Camera</button>
        </div>
    </div>
    <!-- Main Content -->
    <div class="main-content">
        <!-- Bottom Bar -->
        <div class="bottom-bar">
            <div class="left-section">
                <div class="patient-info" id="patientInfo">
                    <div><strong>NAME:</strong> <span id="infoName" contenteditable="false"></span> &nbsp;&nbsp; <strong>AGE:</strong> <span id="infoAge" contenteditable="false"></span> &nbsp; <strong>W:</strong> <span id="infoWeight" contenteditable="false"></span> &nbsp; <strong>H:</strong> <span id="infoHeight" contenteditable="false"></span></div>
                    <div><strong>STATUS:</strong> <span id="infoStatus" contenteditable="false"></span> &nbsp;&nbsp; <strong>DISCHARGE DATE:</strong> <span id="infoDischarge" contenteditable="false"></span></div>
                    <div><strong>RECENT NEED:</strong> <span id="infoAction" contenteditable="false"></span></div>
                </div>
                <div class="date-time-bar" id="datetime"></div>
            </div>
            <div class="activity-section">
                <div class="chart-title">ACTIVITY CHART <span>(Last 24 Hours)</span></div>
                <div class="chart-bars" id="activityBars">
                    <div class="bar"></div>
                    <div class="bar"></div>
                    <div class="bar"></div>
                    <div class="bar"></div>
                    <div class="bar"></div>
                    <div class="bar"></div>
                    <div class="bar"></div>
                    <div class="bar"></div>
                    <div class="bar"></div>
                    <div class="bar"></div>
                    <div class="bar"></div>
                    <div class="bar"></div>
                    <div class="bar"></div>
                    <div class="bar"></div>
                    <div class="bar"></div>
                    <div class="bar"></div>
                    <div class="bar"></div>
                    <div class="bar"></div>
                    <div class="bar"></div>
                    <div class="bar"></div>
                    <div class="bar"></div>
                    <div class="bar"></div>
                    <div class="bar"></div>
                    <div class="bar"></div>
                </div>
                <div class="legend" id="gestureLegend">
                    <!-- Legend will be dynamically generated -->
                </div>
            </div>
            <div class="right-section">
                <div class="right-icons">
                    <i class="bi bi-pencil-square" id="editBtn"></i>
                    <i class="bi bi-hand-index-thumb" id="handConfigBtn"></i>
                    <i class="bi bi-three-dots-vertical" id="threeDotsBtn"></i>
                </div>
            </div>
        </div>
        <!-- Maintab Content -->
        <div class="maintab" id="maintab" style="visibility: visible;">
            <div class="main-container">
                <div class="embedcam">
                    <img id="esp32cam" width="350" height="350" alt="ESP32-CAM Stream" style="position:absolute;top:0;left:0;width:100%;height:100%;border-radius:12px;z-index:1;">
                    <canvas id="handCanvas" width="350" height="350"></canvas>
                    <button id="toggleViewBtn" title="Toggle Full Feed">
                        <i class="bi bi-eye"></i>
                    </button>
                    <p id="warning" class="warning"></p>
                </div>
                <div class="embedchart">
                    <canvas id="barGraph" width="300" height="150" style="margin-right: 30px"></canvas>
                </div>
                <div class="embedgraph">
                    <canvas id="graph" width="1000" height="400"></canvas>
                </div>
<div class="embedlogs">
    <div style="display: flex; justify-content: flex-end; margin-bottom: 6px;">
        <button id="clearLogsBtn" style="background:#FF8A65;color:#fff;border:none;border-radius:6px;padding:6px 14px;font-size:13px;cursor:pointer;">Clear Logs</button>
    </div>
    <div id="logsContainer"></div>
</div>
                <div class="embedhistory">
                    <select id="snapshotDropdown" onchange="showSnapshot()"></select>
                    <div id="snapshotView">
                        <img id="snapshotImage" alt="Snapshot" />
                    </div>
                </div>
            </div>
        </div>
    </div>
    <!-- Modals -->
    <div class="modal-bg" id="modalBg">
        <div class="modal modal-content">
            <span class="close" id="closeModal">&times;</span>
            <h3>Edit Patient Info</h3>
            <form id="editPatientForm">
                <label>Name: <input type="text" id="modalName"></label>
                <label>Age: <input type="text" id="modalAge"></label>
                <label>Weight: <input type="text" id="modalWeight"></label>
                <label>Height: <input type="text" id="modalHeight"></label>
                <label>Status: <input type="text" id="modalStatus"></label>
                <label>Discharge Date: <input type="text" id="modalDischarge"></label>
                <button type="button" class="save-btn" id="savePatientEditBtn">Save</button>
            </form>
        </div>
    </div>
    <div class="modal-bg" id="esp32WifiModalBg">
        <div class="modal modal-content">
            <span class="close" id="closeEsp32WifiModal">&times;</span>
            <h3>Connect ProVision Camera to WiFi</h3>
            <form id="esp32WifiForm">
                <label>Scan and select ProVision Camera:
                    <button type="button" id="scanEsp32Btn" style="margin-left:10px;">Scan</button>
                </label>
                <label>WiFi SSID: <input type="text" id="wifiSSID"></label>
                <label>WiFi Password: <input type="password" id="wifiPassword"></label>
                <button type="button" class="save-btn" id="connectEsp32Btn">Connect</button>
            </form>
            <div id="esp32IpResult" style="margin-top:20px;font-size:18px;"></div>
        </div>
    </div>
    <!-- Hand Gesture Modal -->
    <div class="modal-bg" id="handConfigModalBg">
    <div class="modal modal-content">
        <span class="close" id="closeHandConfigModal">&times;</span>
        <h3>Customize Hand Gesture Messages</h3>
        <form id="handConfigForm">
            <div style="max-height:400px;overflow-y:auto;">
                <div class="gesture-label">
                    <label for="msg_1" style="flex:1;">Thumb-Index: <input type="text" id="msg_1" value=""></label>
                </div>
                <div class="gesture-label">
                    <label for="msg_2" style="flex:1;">Thumb-Middle: <input type="text" id="msg_2" value=""></label>
                </div>
                <div class="gesture-label">
                    <label for="msg_3" style="flex:1;">Thumb-Ring: <input type="text" id="msg_3" value=""></label>
                </div>
                <div class="gesture-label">
                    <label for="msg_4" style="flex:1;">Thumb-Pinky: <input type="text" id="msg_4" value=""></label>
                </div>
                <div class="gesture-label">
                    <label for="msg_5" style="flex:1;">Thumb-Index-Middle: <input type="text" id="msg_5" value=""></label>
                </div>
                <div class="gesture-label">
                    <label for="msg_6" style="flex:1;">Thumb-Index-Ring: <input type="text" id="msg_6" value=""></label>
                </div>
                <div class="gesture-label">
                    <label for="msg_7" style="flex:1;">Thumb-Index-Pinky: <input type="text" id="msg_7" value=""></label>
                </div>
                <div class="gesture-label">
                    <label for="msg_8" style="flex:1;">Thumb-Middle-Ring: <input type="text" id="msg_8" value=""></label>
                </div>
                <div class="gesture-label">
                    <label for="msg_9" style="flex:1;">Thumb-Middle-Pinky: <input type="text" id="msg_9" value=""></label>
                </div>
                <div class="gesture-label">
                    <label for="msg_10" style="flex:1;">Thumb-Ring-Pinky: <input type="text" id="msg_10" value=""></label>
                </div>
                <div class="gesture-label">
                    <label for="msg_11" style="flex:1;">Thumb-Index-Middle-Ring: <input type="text" id="msg_11" value=""></label>
                </div>
                <div class="gesture-label">
                    <label for="msg_12" style="flex:1;">Thumb-Index-Middle-Pinky: <input type="text" id="msg_12" value=""></label>
                </div>
                <div class="gesture-label">
                    <label for="msg_13" style="flex:1;">Thumb-Index-Ring-Pinky: <input type="text" id="msg_13" value=""></label>
                </div>
                <div class="gesture-label">
                    <label for="msg_14" style="flex:1;">Thumb-Middle-Ring-Pinky: <input type="text" id="msg_14" value=""></label>
                </div>
                <div class="gesture-label">
                    <label for="msg_15" style="flex:1;">Thumb-Index-Middle-Ring-Pinky: <input type="text" id="msg_15" value=""></label>
                </div>
            </div>
            <button type="button" class="save-btn" id="saveHandConfigBtn">Save</button>
        </form>
    </div>
</div>

<script>
    // Gesture color palette
    const gestureColors = [
        "#FFD54F", "#FF8A65", "#42A5F5", "#66BB6A", "#BA68C8",
        "#FFB300", "#8D6E63", "#64B5F6", "#81C784", "#F06292",
        "#9575CD", "#4DD0E1", "#D4E157", "#FF7043", "#90A4AE"
    ];

    let gestureMessages = Array(15).fill("");

    // Map gesture message to index for activity chart
    function gestureMessageToIndex() {
        let map = {};
        gestureMessages.forEach((msg, idx) => {
            if (msg) map[msg] = idx;
        });
        return map;
    }

    // Dynamic legend rendering
    function renderGestureLegend() {
        const legend = document.getElementById('gestureLegend');
        legend.innerHTML = '';
        gestureMessages.forEach((msg, idx) => {
            if (msg) {
                const item = document.createElement('div');
                item.className = 'legend-item';
                item.innerHTML = `<div class="legend-box" style="background:${gestureColors[idx]}"></div><span style="white-space:normal;overflow:visible;max-width:none;word-break:break-word;">${msg}</span>`;
                legend.appendChild(item);
            }
        });
        // Add default "No Activity"
        const noAct = document.createElement('div');
        noAct.className = 'legend-item';
        noAct.innerHTML = `<div class="legend-box" style="background:#888"></div><span style="white-space:normal;overflow:visible;max-width:none;word-break:break-word;">No Activity</span>`;
        legend.appendChild(noAct);
    }

    // Track activity logs by hour (24 slots, supports gesture index)
    let activityLogsByHour = Array(24).fill(null).map(() => ({
        gestureIdx: null,
        count: 0
    }));

    // Update activity chart bars for 24 hours
    function updateActivityChartBars() {
        const bars = document.querySelectorAll('#activityBars .bar');
        for (let hour = 0; hour < 24; hour++) {
            const idx = activityLogsByHour[hour].gestureIdx;
            if (idx !== null && gestureMessages[idx]) {
                bars[hour].style.background = gestureColors[idx];
            } else {
                bars[hour].style.background = "#888";
            }
        }
    }

    document.getElementById('clearLogsBtn').onclick = function() {
        document.getElementById('logsContainer').innerHTML = '';
    };

    // Add log and update activity logs by hour
    function addLog(message) {
        const logsContainer = document.getElementById('logsContainer');
        const now = new Date();
        const timestamp = now.toISOString().replace('T', ' ').substring(0, 19);
        const logEntry = document.createElement('div');
        logEntry.textContent = `[${timestamp}]: ${message}`;
        logsContainer.appendChild(logEntry);
        logsContainer.scrollTop = logsContainer.scrollHeight;

        // Update recent action in bottom bar
        document.getElementById("infoAction").textContent = message;

        // Show push notification with sound
        notifyWithSound(message);

        // Track activity by hour
        const hour = now.getHours();
        const map = gestureMessageToIndex();
        if (map[message] !== undefined) {
            activityLogsByHour[hour].gestureIdx = map[message];
            activityLogsByHour[hour].count++;
        }
        updateActivityChartBars();
    }

    // Camera, modal, ESP32, hand tracking, chart, and other logic unchanged
const cameraInfos = {}; // Start with no cameras
let currentCamera = null;

function addCamera() {
    const name = document.getElementById("cameraName").value.trim();
    const ip = document.getElementById("cameraIP").value.trim();
    if (!name || !ip) {
        alert("Please enter both camera name and IP address!");
        return;
    }
    const list = document.getElementById("cameraList");
    const item = document.createElement("div");
    item.className = "camera-item";
    item.setAttribute("data-cam", name);
    item.innerHTML = `
        <span>${name}</span>
        <button onclick="editCamera(this)"><i class="bi bi-pencil"></i></button>
        <button onclick="deleteCamera(this)"><i class="bi bi-trash"></i></button>
    `;
    item.onclick = function(e) {
        if (e.target.tagName === "BUTTON" || e.target.tagName === "I") return;
        selectCamera(name);
    };
    list.appendChild(item);
    document.getElementById("cameraName").value = "";
    document.getElementById("cameraIP").value = "";
    cameraInfos[name] = {
        name: "",
        age: "",
        weight: "",
        height: "",
        status: "",
        discharge: "",
        action: "",
        ip: ip
    };
    selectCamera(name);
}

   function deleteCamera(button) {
    const item = button.parentElement;
    const camName = item.getAttribute("data-cam");
    if (camName === currentCamera) {
        // Remove all info from screen
        currentCamera = null;
        updatePatientInfoDisplay();
        setEmbedCamFeed(""); // Remove camera feed
        document.getElementById("infoAction").textContent = "";
    }
    delete cameraInfos[camName];
    item.remove();
}

// Optionally, updatePatientInfoDisplay to clear fields if currentCamera is null:
function updatePatientInfoDisplay() {
    if (!currentCamera || !cameraInfos[currentCamera]) {
        document.getElementById("infoName").textContent = "";
        document.getElementById("infoAge").textContent = "";
        document.getElementById("infoWeight").textContent = "";
        document.getElementById("infoHeight").textContent = "";
        document.getElementById("infoStatus").textContent = "";
        document.getElementById("infoDischarge").textContent = "";
        document.getElementById("infoAction").textContent = "";
        return;
    }
    const info = cameraInfos[currentCamera];
    document.getElementById("infoName").textContent = info.name || "";
    document.getElementById("infoAge").textContent = info.age || "";
    document.getElementById("infoWeight").textContent = info.weight || "";
    document.getElementById("infoHeight").textContent = info.height || "";
    document.getElementById("infoStatus").textContent = info.status || "";
    document.getElementById("infoDischarge").textContent = info.discharge || "";
    document.getElementById("infoAction").textContent = info.action || "";
}

    function editCamera(button) {
        const item = button.parentElement;
        const camName = item.getAttribute("data-cam");
        const span = item.querySelector("span");
        const currentText = span.textContent;
        const currentIP = cameraInfos[camName] && cameraInfos[camName].ip ? cameraInfos[camName].ip : "";
        const newName = prompt("Edit camera name:", currentText);
        const newIP = prompt("Edit camera IP address:", currentIP);
        if (newName && newName !== camName) {
            span.textContent = newName;
            item.setAttribute("data-cam", newName);
            cameraInfos[newName] = cameraInfos[camName];
            delete cameraInfos[camName];
            if (currentCamera === camName) {
                currentCamera = newName;
            }
        }
        if (newIP) {
            cameraInfos[newName || camName].ip = newIP;
        }
    }
 function selectCamera(name) {
    currentCamera = name;
    document.querySelectorAll(".camera-item").forEach(item => {
        item.classList.toggle("selected", item.getAttribute("data-cam") === name);
    });
    updatePatientInfoDisplay();
    setEmbedCamFeed(cameraInfos[name].ip);
}

function setEmbedCamFeed(ip) {
    const img = document.getElementById('esp32cam');
    const video = document.getElementById('video');

    // Make sure the video element exists if we need it
    if (!video) {
        const vid = document.createElement('video');
        vid.id = 'video';
        vid.width = 350;
        vid.height = 350;
        vid.autoplay = true;
        vid.playsInline = true;
        vid.style.cssText = "position:absolute; top:0; left:0; width:100%; height:100%; border-radius:12px; z-index:1; display:none;";
        document.querySelector('.embedcam').prepend(vid);
    }
    const vid = document.getElementById('video');

    vid.style.display = "none";
    img.style.display = "none";

    if (!ip) {
       return; // No IP, do nothing
    }

    if (ip.toLowerCase() === "webcam") {
        vid.style.display = "block";
        navigator.mediaDevices.getUserMedia({ video: true, audio: false })
            .then(stream => {
                vid.srcObject = stream;
                vid.onloadedmetadata = () => { vid.play(); };
                window.handInputSource = vid;
            })
            .catch(() => {
                document.getElementById('warning').textContent = "Camera access denied or not available.";
                vid.style.display = "none";
            });
    } else {
        img.src = ip;
        img.style.display = "block";
        window.handInputSource = img;
    }
}

    function updatePatientInfoDisplay() {
        const info = cameraInfos[currentCamera] || {};
        document.getElementById("infoName").textContent = info.name || "";
        document.getElementById("infoAge").textContent = info.age || "";
        document.getElementById("infoWeight").textContent = info.weight || "";
        document.getElementById("infoHeight").textContent = info.height || "";
        document.getElementById("infoStatus").textContent = info.status || "";
        document.getElementById("infoDischarge").textContent = info.discharge || "";
        document.getElementById("infoAction").textContent = info.action || "";
    }
    function updateDateTime() {
        const now = new Date();
        const options = { month: 'long', day: 'numeric', year: 'numeric' };
        const dateStr = now.toLocaleDateString('en-US', options);
        const timeStr = now.toLocaleTimeString('en-US', { hour12: false });
        document.getElementById('datetime').textContent = `${dateStr} | ${timeStr}`;
    }
    setInterval(updateDateTime, 1000);
    updateDateTime();
    // Modal logic
    const editBtn = document.getElementById("editBtn");
    const modalBg = document.getElementById("modalBg");
    const closeModal = document.getElementById("closeModal");
    const saveBtn = document.getElementById("savePatientEditBtn");
    saveBtn.onclick = () => {
        cameraInfos[currentCamera] = {
            name: document.getElementById("modalName").value,
            age: document.getElementById("modalAge").value,
            weight: document.getElementById("modalWeight").value,
            height: document.getElementById("modalHeight").value,
            status: document.getElementById("modalStatus").value,
            discharge: document.getElementById("modalDischarge").value,
            action: cameraInfos[currentCamera].action || "",
            ip: cameraInfos[currentCamera].ip || ""
        };
        updatePatientInfoDisplay();
        modalBg.style.display = "none";
    };

    editBtn.onclick = () => {
        if (!currentCamera) {
            alert("Please add and select a camera first.");
            return;
        }
        const info = cameraInfos[currentCamera] || {};
        document.getElementById("modalName").value = info.name || "";
        document.getElementById("modalAge").value = info.age || "";
        document.getElementById("modalWeight").value = info.weight || "";
        document.getElementById("modalHeight").value = info.height || "";
        document.getElementById("modalStatus").value = info.status || "";
        document.getElementById("modalDischarge").value = info.discharge || "";
        // Removed modalAction
        modalBg.style.display = "flex";
    };
    window.onclick = function(event) {
        if (event.target === modalBg) modalBg.style.display = 'none';
    };
    updatePatientInfoDisplay();
    document.querySelectorAll(".camera-item").forEach(item => {
        item.onclick = function(e) {
            if (e.target.tagName === "BUTTON" || e.target.tagName === "I") return;
            selectCamera(item.getAttribute("data-cam"));
        };
    });
    // ESP32 WiFi modal logic
    const threeDotsBtn = document.getElementById('threeDotsBtn');
    const esp32WifiModalBg = document.getElementById('esp32WifiModalBg');
    const closeEsp32WifiModal = document.getElementById('closeEsp32WifiModal');
    const connectEsp32Btn = document.getElementById('connectEsp32Btn');
    const scanEsp32Btn = document.getElementById('scanEsp32Btn');
    const esp32IpResult = document.getElementById('esp32IpResult');
    let selectedDevice = null;
    let selectedCharacteristic = null;
    threeDotsBtn.onclick = () => {
        document.getElementById('wifiSSID').value = '';
        document.getElementById('wifiPassword').value = '';
        esp32IpResult.textContent = '';
        selectedDevice = null;
        selectedCharacteristic = null;
        esp32WifiModalBg.style.display = 'flex';
    };
    closeEsp32WifiModal.onclick = () => {
        esp32WifiModalBg.style.display = 'none';
    };
    window.addEventListener('click', function(event) {
        if (event.target === esp32WifiModalBg) esp32WifiModalBg.style.display = 'none';
    });
    scanEsp32Btn.onclick = async () => {
        esp32IpResult.textContent = "Opening Bluetooth device picker...";
        try {
            const device = await navigator.bluetooth.requestDevice({
                acceptAllDevices: true,
                optionalServices: ['0000ffe0-0000-1000-8000-00805f9b34fb']
            });
            selectedDevice = device;
            esp32IpResult.textContent = `Selected: ${device.name || "Unnamed device"}. Now enter WiFi credentials.`;
            try {
                const SERVICE_UUID = '0000ffe0-0000-1000-8000-00805f9b34fb';
                const CHAR_UUID = '0000ffe1-0000-1000-8000-00805f9b34fb';
                const server = await selectedDevice.gatt.connect();
                const service = await server.getPrimaryService(SERVICE_UUID);
                selectedCharacteristic = await service.getCharacteristic(CHAR_UUID);
            } catch (err) {
                esp32IpResult.textContent = "Bluetooth connection failed: " + err;
                selectedCharacteristic = null;
            }
        } catch (err) {
            esp32IpResult.textContent = "No device selected or scan cancelled.";
            selectedDevice = null;
            selectedCharacteristic = null;
        }
    };
    connectEsp32Btn.onclick = async () => {
        const ssid = document.getElementById('wifiSSID').value.trim();
        const password = document.getElementById('wifiPassword').value.trim();
        if (!selectedCharacteristic) {
            esp32IpResult.textContent = "Please scan and select a Bluetooth device first.";
            return;
        }
        if (!ssid || !password) {
            esp32IpResult.textContent = "Please enter both SSID and password.";
            return;
        }
        esp32IpResult.textContent = "Sending WiFi credentials...";
        try {
            const wifiData = `${ssid};${password}`;
            await selectedCharacteristic.writeValue(new TextEncoder().encode(wifiData));
            esp32IpResult.textContent = "Credentials sent! Waiting for IP address...";
            await selectedCharacteristic.startNotifications();
            selectedCharacteristic.addEventListener('characteristicvaluechanged', (event) => {
                const ip = new TextDecoder().decode(event.target.value);
                esp32IpResult.textContent = `ProVision IP Address: ${ip}`;
            });
        } catch (err) {
            esp32IpResult.textContent = "Bluetooth connection failed: " + err;
        }
    };

    // Hand gesture config modal logic
    const handConfigBtn = document.getElementById("handConfigBtn");
    const handConfigModalBg = document.getElementById("handConfigModalBg");
    const closeHandConfigModal = document.getElementById("closeHandConfigModal");
    const saveHandConfigBtn = document.getElementById("saveHandConfigBtn");
    handConfigBtn.onclick = () => {
        for (let i = 1; i <= 15; i++) {
            document.getElementById("msg_" + i).value = gestureMessages[i - 1] || "";
        }
        handConfigModalBg.style.display = "flex";
    };
    closeHandConfigModal.onclick = () => { handConfigModalBg.style.display = "none"; };
    saveHandConfigBtn.onclick = () => {
        for (let i = 1; i <= 15; i++) {
            gestureMessages[i - 1] = document.getElementById("msg_" + i).value;
        }
        renderGestureLegend();
        updateActivityChartBars();
        handConfigModalBg.style.display = "none";
    };
    window.addEventListener('click', function(event) {
        if (event.target === handConfigModalBg) handConfigModalBg.style.display = 'none';
    });

    // Hand tracking and chart logic
    const video = document.getElementById('video');
    const handCanvas = document.getElementById('handCanvas');
    const ctxHand = handCanvas.getContext('2d', { alpha: true });
    const warningText = document.getElementById('warning');
    const snapshotImage = document.getElementById('snapshotImage');
    let snapshotTimeout;
    let handTracker;
    let gestureLock = false;
    let smoothedLandmarks = null;
    const SMOOTHING_FACTOR = 0.4;

    // --- Hand Zoom & Follow Logic ---
    function getHandBoundingBox(landmarks, width, height, margin = 0.3) {
        let minX = 1, minY = 1, maxX = 0, maxY = 0;
        landmarks.forEach(l => {
            if (l.x < minX) minX = l.x;
            if (l.y < minY) minY = l.y;
            if (l.x > maxX) maxX = l.x;
            if (l.y > maxY) maxY = l.y;
        });
        // Add margin
        const boxWidth = maxX - minX;
        const boxHeight = maxY - minY;
        minX = Math.max(0, minX - boxWidth * margin);
        minY = Math.max(0, minY - boxHeight * margin);
        maxX = Math.min(1, maxX + boxWidth * margin);
        maxY = Math.min(1, maxY + boxHeight * margin);
        return {
            x: minX * width,
            y: minY * height,
            w: (maxX - minX) * width,
            h: (maxY - minY) * height,
            minX, minY, maxX, maxY
        };
    }

    function smoothLandmarks(newLandmarks) {
        if (!smoothedLandmarks) {
            smoothedLandmarks = newLandmarks.map(l => ({...l}));
            return smoothedLandmarks;
        }
        for (let i = 0; i < newLandmarks.length; i++) {
            smoothedLandmarks[i].x = SMOOTHING_FACTOR * smoothedLandmarks[i].x + (1 - SMOOTHING_FACTOR) * newLandmarks[i].x;
            smoothedLandmarks[i].y = SMOOTHING_FACTOR * smoothedLandmarks[i].y + (1 - SMOOTHING_FACTOR) * newLandmarks[i].y;
            smoothedLandmarks[i].z = SMOOTHING_FACTOR * smoothedLandmarks[i].z + (1 - SMOOTHING_FACTOR) * newLandmarks[i].z;
        }
        return smoothedLandmarks;
    }

    // Sharpen filter for handCanvas
    function applySharpenFilter(ctx, width, height) {
        const weights = [
            0, -1,  0,
           -1,  5, -1,
            0, -1,  0
        ];
        const imageData = ctx.getImageData(0, 0, width, height);
        const pixels = imageData.data;
        const copy = new Uint8ClampedArray(pixels);

        for (let y = 1; y < height - 1; y++) {
            for (let x = 1; x < width - 1; x++) {
                for (let c = 0; c < 3; c++) { // R, G, B channels
                    let i = (y * width + x) * 4 + c;
                    let sum = 0;
                    let k = 0;
                    for (let ky = -1; ky <= 1; ky++) {
                        for (let kx = -1; kx <= 1; kx++) {
                            let ni = ((y + ky) * width + (x + kx)) * 4 + c;
                            sum += copy[ni] * weights[k++];
                        }
                    }
                    pixels[i] = Math.min(255, Math.max(0, sum));
                }
            }
        }
        ctx.putImageData(imageData, 0, 0);
    }

    // Toggle full feed/zoom-follow mode
    let fullFeedMode = false;
    const toggleViewBtn = document.getElementById('toggleViewBtn');
    toggleViewBtn.onclick = function() {
        fullFeedMode = !fullFeedMode;
        toggleViewBtn.innerHTML = fullFeedMode
            ? '<i class="bi bi-eye-slash"></i>'
            : '<i class="bi bi-eye"></i>';
    };

    async function loadModel() {
        handTracker = new Hands({ locateFile: file => `https://cdn.jsdelivr.net/npm/@mediapipe/hands/${file}` });
        handTracker.setOptions({
            maxNumHands: 1,
            modelComplexity: 1,
            minDetectionConfidence: 0.7,
            minTrackingConfidence: 0.7
        });
        handTracker.onResults(processResults);
    }
    const pairs = [
        [4, 8],  // Thumb-Index
        [4, 12], // Thumb-Middle
        [4, 16], // Thumb-Ring
        [4, 20]  // Thumb-Pinky
    ];
    const labels = ["Thumb-Index", "Thumb-Middle", "Thumb-Ring", "Thumb-Pinky"];
    const colors = ['#FFAAAA', '#AAAAFF', '#AAFFAA', '#DDAAFF'];
    const ctxGraph = document.getElementById('graph').getContext('2d');
    const datasets = labels.map((label, index) => ({
        label,
        data: Array(50).fill(0),
        borderColor: colors[index],
        fill: false
    }));
    const chart = new Chart(ctxGraph, {
        type: 'line',
        data: { labels: Array(50).fill(''), datasets },
        options: {
            animation: false,
            scales: {
                y: { min: 0, max: 20, ticks: { stepSize: 2, color: 'white' } },
                x: { ticks: { color: 'white' } }
            },
            plugins: {
                legend: { labels: { color: 'white' } }
            }
        }
    });
    function playPing() {
        let audio = document.getElementById('pingSound');
        if (!audio) {
            audio = document.createElement('audio');
            audio.id = 'pingSound';
            audio.src = 'https://cdn.jsdelivr.net/gh/kevinsimper/notify-sound/notify.mp3';
            audio.preload = 'auto';
            document.body.appendChild(audio);
        }
        audio.currentTime = 0;
        audio.play();
    }
    function notifyWithSound(message) {
        if (Notification.permission === "granted") {
            new Notification("ProVision Log", { body: message });
            playPing();
        } else if (Notification.permission !== "denied") {
            Notification.requestPermission().then(function(permission) {
                if (permission === "granted") {
                    new Notification("ProVision Log", { body: message });
                    playPing();
                }
            });
        }
    }
    function calculateDistance(p1, p2) {
        return Math.sqrt((p2.x - p1.x) ** 2 + (p2.y - p1.y) ** 2);
    }

    // --- Gesture detection with delay and finger state memory ---
    let gestureDelayTimeout = null;
    let lastCloseFingers = [false, false, false, false];

   function processResults(results) {
    const input = window.handInputSource;
    ctxHand.clearRect(0, 0, handCanvas.width, handCanvas.height);
    if (!input || !results.multiHandLandmarks || results.multiHandLandmarks.length === 0) {
        warningText.textContent = "No hand detected!";
        gestureLock = false;
        smoothedLandmarks = null;
        lastCloseFingers = [false, false, false, false];
        if (gestureDelayTimeout) {
            clearTimeout(gestureDelayTimeout);
            gestureDelayTimeout = null;
        }
        // Still draw the camera feed if no hand is detected
        if (input && ((input.tagName === "VIDEO" && input.readyState >= 2) || (input.tagName === "IMG" && input.complete))) {
            ctxHand.globalAlpha = 1.0;
            ctxHand.drawImage(input, 0, 0, handCanvas.width, handCanvas.height);
            applySharpenFilter(ctxHand, handCanvas.width, handCanvas.height);
        }
        return;
    }
    warningText.textContent = "";
    const landmarks = smoothLandmarks(results.multiHandLandmarks[0]);
    if (fullFeedMode) {
        ctxHand.globalAlpha = 1.0;
        ctxHand.drawImage(input, 0, 0, handCanvas.width, handCanvas.height);
        applySharpenFilter(ctxHand, handCanvas.width, handCanvas.height);
        ctxHand.strokeStyle = "red";
        ctxHand.lineWidth = 3;
        for (let i = 0; i < landmarks.length; i++) {
            let x = landmarks[i].x * handCanvas.width;
            let y = landmarks[i].y * handCanvas.height;
            ctxHand.beginPath();
            ctxHand.arc(x, y, 5, 0, 2 * Math.PI);
            ctxHand.fillStyle = "red";
            ctxHand.fill();
        }
    } else {
        const w = input.tagName === "VIDEO" ? input.videoWidth : input.naturalWidth;
        const h = input.tagName === "VIDEO" ? input.videoHeight : input.naturalHeight;
        const bbox = getHandBoundingBox(landmarks, w, h, 0.3);
        const boxSize = Math.max(bbox.w, bbox.h);
        let cropX = bbox.x - (boxSize - bbox.w) / 2;
        let cropY = bbox.y - (boxSize - bbox.h) / 2;
        cropX = Math.max(0, Math.min(cropX, w - boxSize));
        cropY = Math.max(0, Math.min(cropY, h - boxSize));
        ctxHand.globalAlpha = 1.0;
        ctxHand.drawImage(
            input,
            cropX, cropY, boxSize, boxSize,
            0, 0, handCanvas.width, handCanvas.height
        );
        applySharpenFilter(ctxHand, handCanvas.width, handCanvas.height);
        ctxHand.strokeStyle = "red";
        ctxHand.lineWidth = 3;
        for (let i = 0; i < landmarks.length; i++) {
            let x = (landmarks[i].x * w - cropX) / boxSize * handCanvas.width;
            let y = (landmarks[i].y * h - cropY) / boxSize * handCanvas.height;
            ctxHand.beginPath();
            ctxHand.arc(x, y, 5, 0, 2 * Math.PI);
            ctxHand.fillStyle = "red";
            ctxHand.fill();
        }
    }
        let distances = [];
        const baseDist = calculateDistance(landmarks[0], landmarks[5]);
        pairs.forEach(([i, j], index) => {
            let dist = calculateDistance(landmarks[i], landmarks[j]) / baseDist * 10;
            distances.push(dist);
            chart.data.datasets[index].data.push(dist);
            if (chart.data.datasets[index].data.length > 50) chart.data.datasets[index].data.shift();
        });
        updateBarGraph(distances);
        chart.update();
        const threshold = 4;
        const closeFingers = distances.map(d => d < threshold);

        // All possible combinations (1 to 4 fingers)
        const combos = [
            [true, false, false, false], // Thumb-Index
            [false, true, false, false], // Thumb-Middle
            [false, false, true, false], // Thumb-Ring
            [false, false, false, true], // Thumb-Pinky
            [true, true, false, false],  // Thumb-Index-Middle
            [true, false, true, false],  // Thumb-Index-Ring
            [true, false, false, true],  // Thumb-Index-Pinky
            [false, true, true, false],  // Thumb-Middle-Ring
            [false, true, false, true],  // Thumb-Middle-Pinky
            [false, false, true, true],  // Thumb-Ring-Pinky
            [true, true, true, false],   // Thumb-Index-Middle-Ring
            [true, true, false, true],   // Thumb-Index-Middle-Pinky
            [true, false, true, true],   // Thumb-Index-Ring-Pinky
            [false, true, true, true],   // Thumb-Middle-Ring-Pinky
            [true, true, true, true]     // Thumb-Index-Middle-Ring-Pinky
        ];

        // Delay logic for gesture detection
        if (!gestureLock) {
            if (closeFingers.some(Boolean)) {
                if (JSON.stringify(closeFingers) !== JSON.stringify(lastCloseFingers)) {
                    lastCloseFingers = [...closeFingers];
                    if (gestureDelayTimeout) clearTimeout(gestureDelayTimeout);
                    gestureDelayTimeout = setTimeout(() => {
                        for (let i = 0; i < combos.length; i++) {
                            if (
                                lastCloseFingers[0] === combos[i][0] &&
                                lastCloseFingers[1] === combos[i][1] &&
                                lastCloseFingers[2] === combos[i][2] &&
                                lastCloseFingers[3] === combos[i][3]
                            ) {
                                if (gestureMessages[i]) {
                                    handleGestureDetected(gestureMessages[i]);
                                    gestureLock = true;
                                }
                                break;
                            }
                        }
                    }, 200);
                }
            } else {
                lastCloseFingers = [false, false, false, false];
                if (gestureDelayTimeout) {
                    clearTimeout(gestureDelayTimeout);
                    gestureDelayTimeout = null;
                }
            }
        } else if (!closeFingers.some(Boolean)) {
            gestureLock = false;
            lastCloseFingers = [false, false, false, false];
            if (gestureDelayTimeout) {
                clearTimeout(gestureDelayTimeout);
                gestureDelayTimeout = null;
            }
        }
    }

    function sendIFTTTNotification(message) {
    // Replace with your actual IFTTT key
    const iftttKey = "pulPth0JurtXbV-QSHskg6qYSOa_xWC0shA_FgQka21";
    const url = `https://maker.ifttt.com/trigger/notif_new/with/key/${iftttKey}`;
    fetch(url, {
        method: "POST",
        headers: { "Content-Type": "application/json" },
        body: JSON.stringify({ value1: message })
    });
}

    function captureGraphSnapshot(logMessage) {
        const graphCanvas = document.getElementById('graph');
        if (!graphCanvas) return;
        const snapshot = graphCanvas.toDataURL();
        const timestamp = new Date().toISOString().replace('T', ' ').substring(0, 19);
        const entry = `${timestamp} - ${logMessage}`;
        if (!window.snapshots) window.snapshots = {};
        window.snapshots[entry] = snapshot;
        const dropdown = document.getElementById('snapshotDropdown');
        const option = document.createElement('option');
        option.value = entry;
        option.textContent = entry;
        dropdown.appendChild(option);
        dropdown.value = entry;
        showSnapshot();
    }
    function showSnapshot() {
        const dropdown = document.getElementById('snapshotDropdown');
        const selectedEntry = dropdown.value;
        const snapshot = window.snapshots[selectedEntry];
        if (snapshot) {
            snapshotImage.src = snapshot;
        }
    }
    const GOOGLE_SCRIPT_URL = 'https://script.google.com/macros/s/AKfycbw1aSFh1DzRdWxZ_RnRpDuPzN8mHsgBym4IP2Ey3KYq6iI/exec';

    // Upload log to Google Spreadsheet cell A2
    function uploadLogToGoogleSheet(logText) {
        fetch(GOOGLE_SCRIPT_URL, {
            method: 'POST',
            headers: { 'Content-Type': 'application/x-www-form-urlencoded' },
            body: `value=${encodeURIComponent(logText)}`
        })
        .then(response => response.json())
        .then(data => {
            // Optionally handle success
            // console.log('Google Sheet response:', data);
        })
        .catch(err => {
            // Optionally handle error
            // console.error('Google Sheet error:', err);
        });
    }

    // Update handleGestureDetected to upload log
    function handleGestureDetected(message) {
    addLog(message);
    clearTimeout(snapshotTimeout);
    snapshotTimeout = setTimeout(() => captureGraphSnapshot(message), 500);

    const logsContainer = document.getElementById('logsContainer');
    const lastLog = logsContainer.lastChild ? logsContainer.lastChild.textContent : message;
    uploadLogToGoogleSheet(lastLog);

    // Fire IFTTT webhook with the recent log
    sendIFTTTNotification(lastLog);
}
    const ctxBarGraph = document.getElementById('barGraph').getContext('2d');
    const barData = Array(pairs.length).fill(0);
    function drawBarGraph() {
        ctxBarGraph.clearRect(0, 0, 300, 150);
        const maxHeight = 100;
        const baseY = 130;
        const barWidth = 30;
        const spacing = 35;
        ctxBarGraph.strokeStyle = 'white';
        ctxBarGraph.lineWidth = 4;
        barData.forEach((value, index) => {
            const barHeight = Math.min((value / 20) * maxHeight, maxHeight);
            const x = spacing + index * (barWidth + spacing);
            ctxBarGraph.beginPath();
            ctxBarGraph.moveTo(x + barWidth / 2, baseY);
            ctxBarGraph.lineTo(x + barWidth / 2, baseY - barHeight);
            ctxBarGraph.stroke();
            ctxBarGraph.fillStyle = colors[index];
            ctxBarGraph.fillRect(x, baseY - barHeight - 5, barWidth, 5);
            ctxBarGraph.fillStyle = 'white';
            ctxBarGraph.textAlign = 'center';
            ctxBarGraph.font = '12px Arial';
            ctxBarGraph.fillText(labels[index], x + barWidth / 2, baseY + 15);
        });
    }
    function updateBarGraph(distances) {
        for (let i = 0; i < pairs.length; i++) {
            barData[i] = distances[i];
        }
        drawBarGraph();
    }
async function detectHandsLoop() {
    while (true) {
        const input = window.handInputSource;
        if (input && ((input.tagName === "VIDEO" && input.readyState === 4) ||
                      (input.tagName === "IMG" && input.complete && input.naturalWidth > 0))) {
            await handTracker.send({ image: input });
        }
        await new Promise(resolve => setTimeout(resolve, 60));
    }
}

    async function main() {
        await loadModel();
        detectHandsLoop();
    }

    // --- MODIFICATION FOR STANDALONE OPERATION ---
    document.addEventListener('DOMContentLoaded', function() {
        const standaloneCamName = "ESP32-CAM";
        // The IP is the root of the server, and the stream is at the /stream endpoint
        const standaloneCamIp = "/stream"; 

        // Check if this camera already exists
        if (!cameraInfos[standaloneCamName]) {
            const list = document.getElementById("cameraList");
            const item = document.createElement("div");
            item.className = "camera-item";
            item.setAttribute("data-cam", standaloneCamName);
            item.innerHTML = `<span>${standaloneCamName}</span>`; // Removed edit/delete buttons for simplicity
            item.onclick = function() { selectCamera(standaloneCamName); };
            list.appendChild(item);

            cameraInfos[standaloneCamName] = {
                name: "Default Patient",
                age: "", weight: "", height: "",
                status: "Monitoring",
                discharge: "", action: "",
                ip: standaloneCamIp
            };

            // Automatically select the camera and start the main application logic
            selectCamera(standaloneCamName);
            main();
        }
    });
    // --- END OF MODIFICATION ---


    // Initialize chart bars and legend on load
    renderGestureLegend();
    updateActivityChartBars();
</script>
</body>
</html>
)rawliteral";