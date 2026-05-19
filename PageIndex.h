const char MAIN_page[] PROGMEM = R"=====(
<!DOCTYPE html>
<html>
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1">
    <title>ĐIỆN TỬ Y SINH</title>
    <style>
        * {
            margin: 0;
            padding: 0;
            box-sizing: border-box;
        }
        
        body {
            font-family: 'Roboto', 'Segoe UI', sans-serif;
            background: linear-gradient(135deg, #0f2027, #203a43, #2c5364);
            color: #fff;
            min-height: 100vh;
            padding: 20px;
        }
        
        .container {
            max-width: 1200px;
            margin: 0 auto;
            background: rgba(255, 255, 255, 0.05);
            backdrop-filter: blur(10px);
            border-radius: 20px;
            padding: 30px;
            box-shadow: 0 20px 50px rgba(0, 0, 0, 0.3);
            border: 1px solid rgba(255, 255, 255, 0.1);
        }
        
        .header {
            text-align: center;
            margin-bottom: 30px;
            padding-bottom: 20px;
            border-bottom: 2px solid rgba(255, 255, 255, 0.1);
        }
        
        .header h1 {
            font-size: 2.5em;
            margin-bottom: 10px;
            background: linear-gradient(45deg, #00c6ff, #0072ff);
            -webkit-background-clip: text;
            -webkit-text-fill-color: transparent;
            text-shadow: 0 2px 10px rgba(0, 114, 255, 0.3);
        }
        
        .header p {
            color: #a0a0a0;
            font-size: 1.1em;
        }
        
        .status-grid {
            display: grid;
            grid-template-columns: repeat(auto-fit, minmax(250px, 1fr));
            gap: 20px;
            margin-bottom: 30px;
        }
        
        .status-card {
            background: rgba(255, 255, 255, 0.08);
            border-radius: 15px;
            padding: 25px;
            text-align: center;
            transition: transform 0.3s ease, background 0.3s ease;
            border: 1px solid rgba(255, 255, 255, 0.05);
        }
        
        .status-card:hover {
            transform: translateY(-5px);
            background: rgba(255, 255, 255, 0.12);
        }
        
        .status-icon {
            font-size: 2em;
            margin-bottom: 15px;
        }
        
        .status-label {
            font-size: 0.9em;
            color: #a0a0a0;
            margin-bottom: 10px;
            text-transform: uppercase;
            letter-spacing: 1px;
        }
        
        .status-value {
            font-size: 2.5em;
            font-weight: bold;
            color: #00ff88;
            text-shadow: 0 0 10px rgba(0, 255, 136, 0.3);
        }
        
        .status-unit {
            font-size: 0.8em;
            color: #a0a0a0;
            margin-left: 5px;
        }
        
        .voltage-card .status-value {
            color: #ff4081;
            text-shadow: 0 0 10px rgba(255, 64, 129, 0.3);
        }
        
        .graph-container {
            background: rgba(0, 0, 0, 0.3);
            border-radius: 15px;
            padding: 25px;
            margin-bottom: 30px;
            border: 1px solid rgba(255, 255, 255, 0.05);
        }
        
        .graph-header {
            display: flex;
            justify-content: space-between;
            align-items: center;
            margin-bottom: 20px;
            padding-bottom: 15px;
            border-bottom: 1px solid rgba(255, 255, 255, 0.1);
        }
        
        .graph-title {
            font-size: 1.5em;
            font-weight: bold;
            color: #fff;
        }
        
        .graph-subtitle {
            color: #a0a0a0;
            font-size: 0.9em;
        }
        
        .graph-wrapper {
            position: relative;
            height: 400px;
            background: rgba(0, 0, 0, 0.2);
            border-radius: 10px;
            overflow: hidden;
        }
        
        .controls {
            display: flex;
            justify-content: center;
            gap: 20px;
            margin: 30px 0;
            flex-wrap: wrap;
        }
        
        .control-btn {
            padding: 15px 30px;
            border: none;
            border-radius: 50px;
            font-size: 1.1em;
            font-weight: bold;
            cursor: pointer;
            transition: all 0.3s ease;
            display: flex;
            align-items: center;
            gap: 10px;
            min-width: 200px;
            justify-content: center;
        }
        
        .btn-start {
            background: linear-gradient(45deg, #00b09b, #96c93d);
            color: white;
        }
        
        .btn-stop {
            background: linear-gradient(45deg, #ff416c, #ff4b2b);
            color: white;
        }
        
        .btn-export {
            background: linear-gradient(45deg, #8a2387, #f27121);
            color: white;
        }
        
        .btn-sleep {
            background: linear-gradient(45deg, #2193b0, #6dd5ed);
            color: white;
        }
        
        .control-btn:hover {
            transform: translateY(-3px);
            box-shadow: 0 10px 20px rgba(0, 0, 0, 0.3);
        }
        
        .control-btn:active {
            transform: translateY(0);
        }
        
        .data-section {
            background: rgba(255, 255, 255, 0.05);
            border-radius: 15px;
            padding: 25px;
            margin-top: 30px;
        }
        
        .data-header {
            display: flex;
            justify-content: space-between;
            align-items: center;
            margin-bottom: 20px;
        }
        
        .data-title {
            font-size: 1.5em;
            font-weight: bold;
        }
        
        .data-controls {
            display: flex;
            gap: 10px;
        }
        
        textarea {
            width: 100%;
            height: 200px;
            background: rgba(0, 0, 0, 0.3);
            border: 1px solid rgba(255, 255, 255, 0.1);
            border-radius: 10px;
            padding: 15px;
            color: #00ff88;
            font-family: 'Monaco', 'Consolas', monospace;
            font-size: 0.9em;
            resize: vertical;
            margin-bottom: 15px;
        }
        
        .footer {
            text-align: center;
            margin-top: 40px;
            padding-top: 20px;
            border-top: 1px solid rgba(255, 255, 255, 0.1);
            color: #a0a0a0;
            font-size: 0.9em;
        }
        
        .axis-label {
            position: absolute;
            font-size: 12px;
            color: #a0a0a0;
        }
        
        .y-axis {
            left: 10px;
            top: 50%;
            transform: translateY(-50%) rotate(-90deg);
            transform-origin: left center;
        }
        
        .x-axis {
            bottom: 10px;
            left: 50%;
            transform: translateX(-50%);
        }
        
        .grid-line {
            stroke: rgba(255, 255, 255, 0.1);
            stroke-width: 1;
        }
        
        .waveform {
            stroke: #00ff88;
            stroke-width: 2;
            fill: none;
            filter: drop-shadow(0 0 10px rgba(0, 255, 136, 0.5));
        }
        
        .voltage-line {
            stroke: #ff4081;
            stroke-width: 3;
            stroke-dasharray: 5, 5;
        }
        
        .cursor-line {
            stroke: rgba(255, 255, 255, 0.5);
            stroke-width: 1;
            stroke-dasharray: 3, 3;
        }
        
        .annotation {
            fill: #ff4081;
            font-size: 12px;
            font-weight: bold;
        }
        
        .notification {
            position: fixed;
            top: 20px;
            right: 20px;
            padding: 15px 25px;
            border-radius: 10px;
            background: rgba(255, 255, 255, 0.1);
            backdrop-filter: blur(10px);
            border: 1px solid rgba(255, 255, 255, 0.2);
            transform: translateX(150%);
            transition: transform 0.3s ease;
            z-index: 1000;
        }
        
        .notification.show {
            transform: translateX(0);
        }
        
        .heartbeat {
            animation: heartbeat 1.5s ease-in-out infinite;
        }
        
        @keyframes heartbeat {
            0% { transform: scale(1); }
            5% { transform: scale(1.1); }
            10% { transform: scale(1); }
            15% { transform: scale(1.1); }
            20% { transform: scale(1); }
        }
        
        @media (max-width: 768px) {
            .container {
                padding: 15px;
            }
            
            .status-grid {
                grid-template-columns: 1fr;
            }
            
            .controls {
                flex-direction: column;
                align-items: center;
            }
            
            .control-btn {
                width: 100%;
                max-width: 300px;
            }
            
            .graph-wrapper {
                height: 300px;
            }
        }
        .logo-header {
            display: inline-block;
             width: 1em;                 /* Kích thước bằng với icon trước */
            height: 1em;
             vertical-align: middle;     /* Căn giữa theo chiều dọc */
            filter: drop-shadow(0 2px 10px rgba(0, 114, 255, 0.3));
             margin-right: 10px;         /* Khoảng cách với text */
}
    </style>
    <link rel="stylesheet" href="https://cdnjs.cloudflare.com/ajax/libs/font-awesome/6.0.0/css/all.min.css">
</head>
<body>
    
    <div class="container">
        <div class="header">
            <h1>
    <img src="data:image/png;base64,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"
 
         class="heartbeat logo-header"> 
    ĐIỆN TỬ Y SINH
</h1> Báo Cáo Bài Tập Lớn</h1>
            <p>Đo Nhịp Tim với Max30102</p>
        </div>
        
        <div class="status-grid">
            <div class="status-card voltage-card">
                <div class="status-icon"><i class="fas fa-bolt"></i></div>
                <div class="status-label">Analog Voltage</div>
                <div class="status-value" id="voltageValue">0.000</div>
                <div class="status-unit">Volts (V)</div>
            </div>
            
            <div class="status-card">
                <div class="status-icon"><i class="fas fa-heart heartbeat"></i></div>
                <div class="status-label">Heart Rate</div>
                <div class="status-value" id="hrValue">0</div>
                <div class="status-unit">BPM</div>
            </div>
            
            <div class="status-card">
                <div class="status-icon"><i class="fas fa-lungs"></i></div>
                <div class="status-label">Blood Oxygen</div>
                <div class="status-value" id="spo2Value">0</div>
                <div class="status-unit">% SpO₂</div>
            </div>
            
            <div class="status-card">
                <div class="status-icon"><i class="fas fa-clock"></i></div>
                <div class="status-label">Time</div>
                <div class="status-value" id="timeValue">00:00:00</div>
                <div class="status-unit">HH:MM:SS</div>
            </div>
        </div>
        
        <div class="graph-container">
            <div class="graph-header">
                <div>
                    <div class="graph-title">Real-time Voltage Waveform</div>
                    <div class="graph-subtitle">Analog Signal vs Time Domain</div>
                </div>
                <div style="color: #a0a0a0;">
                    <span id="cursorTime">0.0s</span> | 
                    <span id="cursorVoltage">0.000V</span>
                </div>
            </div>
            
            <div class="graph-wrapper" id="graphWrapper">
                <svg id="waveformSVG" width="100%" height="100%"></svg>
                <div class="axis-label y-axis">Voltage (V)</div>
                <div class="axis-label x-axis">Time (s)</div>
            </div>
            
            <div style="display: flex; justify-content: center; gap: 20px; margin-top: 15px;">
                <div style="display: flex; align-items: center; gap: 5px;">
                    <div style="width: 20px; height: 3px; background: #00ff88;"></div>
                    <span style="color: #a0a0a0; font-size: 0.9em;">Waveform</span>
                </div>
                <div style="display: flex; align-items: center; gap: 5px;">
                    <div style="width: 20px; height: 3px; background: #ff4081; border-dash: 5px;"></div>
                    <span style="color: #a0a0a0; font-size: 0.9em;">Voltage Level</span>
                </div>
            </div>
        </div>
        
        <div class="controls">
            <button class="control-btn btn-export" onclick="exportCSV()">
                <i class="fas fa-download"></i> Export CSV Data
            </button>
            <button class="control-btn btn-sleep" onclick="sendControl('sleep')">
                <i class="fas fa-moon"></i> Deep Sleep Mode
            </button>
        </div>
        
        <div class="data-section">
            <div class="data-header">
                <div class="data-title">Real-time Data Log</div>
                <div class="data-controls">
                    <button class="control-btn" onclick="clearLog()" style="padding: 8px 16px; font-size: 0.9em;">
                        <i class="fas fa-trash"></i> Clear
                    </button>
                    <button class="control-btn" onclick="copyLog()" style="padding: 8px 16px; font-size: 0.9em;">
                        <i class="fas fa-copy"></i> Copy
                    </button>
                </div>
            </div>
            <textarea id="dataLog" readonly>Timestamp(ms),Voltage(V),HeartRate(BPM),SpO2(%),IR_Value
Waiting for data...</textarea>
        </div>
        
        <div class="footer">
            <p>Đặng Thành Đạt & Nguyễn Văn Thanh | TH&CN1 | Max30102</p>
            <p style="margin-top: 10px; font-size: 0.8em;">
                <i class="fas fa-info-circle"></i> X-Axis: Time (seconds) | Y-Axis: Analog Voltage (0-3.3V) | Sampling Rate: 100Hz
            </p>
        </div>
    </div>

    <div id="notification" class="notification"></div>

    <script>
        // SVG and Graph Variables
        const svg = document.getElementById('waveformSVG');
        const graphWrapper = document.getElementById('graphWrapper');
        let svgWidth = 0;
        let svgHeight = 0;
        
        // Data buffers
        let voltageData = [];
        let timeData = [];
        let maxDataPoints = 500; // 5 seconds at 100Hz
        
        // Cursor position
        let cursorX = 0;
        let isDragging = false;
        
        // Initialize SVG
        function initSVG() {
            svgWidth = graphWrapper.clientWidth;
            svgHeight = graphWrapper.clientHeight;
            
            // Clear SVG
            svg.innerHTML = '';
            
            // Draw grid
            drawGrid();
            
            // Draw axes
            drawAxes();
            
            // Initialize cursor
            initCursor();
        }
        
        // Draw grid
        function drawGrid() {
            const gridGroup = document.createElementNS('http://www.w3.org/2000/svg', 'g');
            gridGroup.classList.add('grid-group');
            
            // Vertical grid lines (time)
            for (let i = 0; i <= 10; i++) {
                const x = (i / 10) * svgWidth;
                const line = document.createElementNS('http://www.w3.org/2000/svg', 'line');
                line.setAttribute('x1', x);
                line.setAttribute('y1', 0);
                line.setAttribute('x2', x);
                line.setAttribute('y2', svgHeight);
                line.classList.add('grid-line');
                gridGroup.appendChild(line);
            }
            
            // Horizontal grid lines (voltage)
            for (let i = 0; i <= 5; i++) {
                const y = (i / 5) * svgHeight;
                const line = document.createElementNS('http://www.w3.org/2000/svg', 'line');
                line.setAttribute('x1', 0);
                line.setAttribute('y1', y);
                line.setAttribute('x2', svgWidth);
                line.setAttribute('y2', y);
                line.classList.add('grid-line');
                gridGroup.appendChild(line);
            }
            
            svg.appendChild(gridGroup);
        }
        
        // Draw axes
        function drawAxes() {
            const axesGroup = document.createElementNS('http://www.w3.org/2000/svg', 'g');
            
            // X-axis
            const xAxis = document.createElementNS('http://www.w3.org/2000/svg', 'line');
            xAxis.setAttribute('x1', 0);
            xAxis.setAttribute('y1', svgHeight);
            xAxis.setAttribute('x2', svgWidth);
            xAxis.setAttribute('y2', svgHeight);
            xAxis.setAttribute('stroke', 'rgba(255, 255, 255, 0.3)');
            xAxis.setAttribute('stroke-width', '2');
            axesGroup.appendChild(xAxis);
            
            // Y-axis
            const yAxis = document.createElementNS('http://www.w3.org/2000/svg', 'line');
            yAxis.setAttribute('x1', 0);
            yAxis.setAttribute('y1', 0);
            yAxis.setAttribute('x2', 0);
            yAxis.setAttribute('y2', svgHeight);
            yAxis.setAttribute('stroke', 'rgba(255, 255, 255, 0.3)');
            yAxis.setAttribute('stroke-width', '2');
            axesGroup.appendChild(yAxis);
            
            // Axis labels
            
            
            svg.appendChild(axesGroup);
        }
        
        // Initialize cursor
        function initCursor() {
            const cursorGroup = document.createElementNS('http://www.w3.org/2000/svg', 'g');
            cursorGroup.id = 'cursor-group';
            
            // Cursor line
            const cursorLine = document.createElementNS('http://www.w3.org/2000/svg', 'line');
            cursorLine.id = 'cursor-line';
            cursorLine.setAttribute('x1', 0);
            cursorLine.setAttribute('y1', 0);
            cursorLine.setAttribute('x2', 0);
            cursorLine.setAttribute('y2', svgHeight);
            cursorLine.classList.add('cursor-line');
            cursorGroup.appendChild(cursorLine);
            
            // Cursor circle
            const cursorCircle = document.createElementNS('http://www.w3.org/2000/svg', 'circle');
            cursorCircle.id = 'cursor-circle';
            cursorCircle.setAttribute('cx', 0);
            cursorCircle.setAttribute('cy', svgHeight / 2);
            cursorCircle.setAttribute('r', 6);
            cursorCircle.setAttribute('fill', '#ff4081');
            cursorCircle.setAttribute('stroke', 'white');
            cursorCircle.setAttribute('stroke-width', '2');
            cursorCircle.setAttribute('filter', 'drop-shadow(0 0 5px rgba(255, 64, 129, 0.8))');
            cursorGroup.appendChild(cursorCircle);
            
            svg.appendChild(cursorGroup);
            
            // Add mouse events
            svg.addEventListener('mousemove', handleMouseMove);
            svg.addEventListener('mousedown', () => isDragging = true);
            svg.addEventListener('mouseup', () => isDragging = false);
            svg.addEventListener('mouseleave', () => isDragging = false);
        }
        
        // Handle mouse movement
        function handleMouseMove(event) {
            const rect = svg.getBoundingClientRect();
            cursorX = event.clientX - rect.left;
            
            if (cursorX < 0) cursorX = 0;
            if (cursorX > svgWidth) cursorX = svgWidth;
            
            if (isDragging) {
                updateCursor();
            }
        }
        
        // Update cursor position
        function updateCursor() {
            const cursorLine = document.getElementById('cursor-line');
            const cursorCircle = document.getElementById('cursor-circle');
            
            if (!cursorLine || !cursorCircle) return;
            
            cursorLine.setAttribute('x1', cursorX);
            cursorLine.setAttribute('x2', cursorX);
            
            // Find corresponding voltage
            const timeRatio = cursorX / svgWidth;
            const dataIndex = Math.floor(timeRatio * voltageData.length);
            
            if (dataIndex >= 0 && dataIndex < voltageData.length) {
                const voltage = voltageData[dataIndex];
                const voltageY = svgHeight - (voltage / 3.3 * svgHeight);
                
                cursorCircle.setAttribute('cx', cursorX);
                cursorCircle.setAttribute('cy', voltageY);
                
                // Update cursor info
                const timeValue = (timeRatio * 5).toFixed(2); // 5-second window
                document.getElementById('cursorTime').textContent = `${timeValue}s`;
                document.getElementById('cursorVoltage').textContent = `${voltage.toFixed(3)}V`;
            }
        }
        
        // Update waveform - ĐÃ SỬA: XÓA TEXT CŨ
        function updateWaveform(voltage, timestamp) {
            // Add new data
            voltageData.push(parseFloat(voltage));
            timeData.push(parseInt(timestamp));
            
            // Keep only recent data
            if (voltageData.length > maxDataPoints) {
                voltageData.shift();
                timeData.shift();
            }
            
            // Clear old waveform
            const oldWaveform = document.getElementById('waveform-path');
            if (oldWaveform) oldWaveform.remove();
            
            // Clear old voltage line và text
            const oldVoltageLine = document.getElementById('voltage-line');
            if (oldVoltageLine) oldVoltageLine.remove();
            
            const oldVoltageText = document.getElementById('voltage-text'); // THÊM DÒNG NÀY
            if (oldVoltageText) oldVoltageText.remove(); // THÊM DÒNG NÀY
            
            // Draw new waveform
            if (voltageData.length > 1) {
                drawWaveform();
                drawVoltageLevel();
            }
            
            // Update cursor if dragging
            if (isDragging) {
                updateCursor();
            }
        }
        
        // Draw waveform
        function drawWaveform() {
            const pathGroup = document.createElementNS('http://www.w3.org/2000/svg', 'g');
            
            // Create path
            const path = document.createElementNS('http://www.w3.org/2000/svg', 'path');
            path.id = 'waveform-path';
            path.classList.add('waveform');
            
            let pathData = 'M ';
            
            for (let i = 0; i < voltageData.length; i++) {
                const x = (i / (voltageData.length - 1)) * svgWidth;
                const voltage = voltageData[i];
                const y = svgHeight - (voltage / 3.3 * svgHeight);
                
                if (i === 0) {
                    pathData += `${x},${y} `;
                } else {
                    pathData += `L ${x},${y} `;
                }
            }
            
            path.setAttribute('d', pathData);
            pathGroup.appendChild(path);
            
            svg.appendChild(pathGroup);
        }
        
        // Draw voltage level line - ĐÃ SỬA: THÊM ID CHO TEXT
        function drawVoltageLevel() {
            if (voltageData.length === 0) return;
            
            const currentVoltage = voltageData[voltageData.length - 1];
            const y = svgHeight - (currentVoltage / 3.3 * svgHeight);
            
            const lineGroup = document.createElementNS('http://www.w3.org/2000/svg', 'g');
            
            // Horizontal line at current voltage
            const voltageLine = document.createElementNS('http://www.w3.org/2000/svg', 'line');
            voltageLine.id = 'voltage-line';
            voltageLine.classList.add('voltage-line');
            voltageLine.setAttribute('x1', 0);
            voltageLine.setAttribute('y1', y);
            voltageLine.setAttribute('x2', svgWidth);
            voltageLine.setAttribute('y2', y);
            lineGroup.appendChild(voltageLine);
            
            // Voltage annotation - ĐÃ SỬA: THÊM ID
            const annotation = document.createElementNS('http://www.w3.org/2000/svg', 'text');
            annotation.id = 'voltage-text'; // THÊM ID NÀY
            annotation.classList.add('annotation');
            annotation.setAttribute('x', svgWidth - 60);
            annotation.setAttribute('y', y - 10);
            annotation.setAttribute('text-anchor', 'end');
            annotation.textContent = `${currentVoltage.toFixed(3)} V`;
            lineGroup.appendChild(annotation);
            
            svg.appendChild(lineGroup);
        }
        
        // Event Source for real-time data
        let eventSource = null;
        
        function connectEventSource() {
            if (eventSource) {
                eventSource.close();
            }
            
            eventSource = new EventSource('/events');
            
            eventSource.addEventListener('allDataJSON', function(e) {
                try {
                    const data = JSON.parse(e.data);
                    
                    // Update status values
                    document.getElementById('voltageValue').textContent = 
                        parseFloat(data.voltage).toFixed(3);
                    document.getElementById('hrValue').textContent = data.heart_rate;
                    document.getElementById('spo2Value').textContent = data.spo2;
                    document.getElementById('timeValue').textContent = data.formatted_time;
                    
                    // Update waveform
                    updateWaveform(data.voltage, data.timestamp);
                    
                    // Update data log
                    updateDataLog(data);
                    
                } catch (error) {
                    console.error('Error parsing data:', error);
                }
            });
            
            eventSource.onerror = function() {
                console.log('EventSource disconnected, reconnecting...');
                setTimeout(connectEventSource, 3000);
            };
        }
        
        // Update data log
        function updateDataLog(data) {
            const logTextarea = document.getElementById('dataLog');
            const timestamp = parseInt(data.timestamp);
            const voltage = parseFloat(data.voltage).toFixed(3);
            const hr = data.heart_rate;
            const spo2 = data.spo2;
            const irValue = data.ir_value || '0';
            
            const logEntry = `${timestamp},${voltage},${hr},${spo2},${irValue}`;
            
            let currentLog = logTextarea.value;
            let lines = currentLog.split('\n');
            
            // Remove "Waiting for data..." if present
            if (lines[lines.length - 1].includes('Waiting for data')) {
                lines.pop();
            }
            
            // Add header if not present
            if (lines.length === 0 || !lines[0].includes('Timestamp')) {
                lines.unshift('Timestamp(ms),Voltage(V),HeartRate(BPM),SpO2(%),IR_Value');
            }
            
            // Add new entry
            lines.push(logEntry);
            
            // Keep only last 100 entries
            if (lines.length > 101) {
                lines = lines.slice(0, 101);
            }
            
            logTextarea.value = lines.join('\n');
            logTextarea.scrollTop = logTextarea.scrollHeight;
        }
        
        // Control functions
        function sendControl(action) {
            fetch(`/control?action=${action}`)
                .then(response => response.text())
                .then(data => {
                    showNotification(`Action executed: ${action}`, 'success');
                })
                .catch(error => {
                    console.error('Error:', error);
                    showNotification('Failed to execute action', 'error');
                });
        }
        
        // Export CSV
        function exportCSV() {
            window.open('/data.csv', '_blank');
            showNotification('CSV data exported successfully', 'success');
        }
        
        // Clear log
        function clearLog() {
            if (confirm('Are you sure you want to clear the data log?')) {
                document.getElementById('dataLog').value = 
                    'Timestamp(ms),Voltage(V),HeartRate(BPM),SpO2(%),IR_Value\nWaiting for data...';
                showNotification('Data log cleared', 'info');
            }
        }
        
        // Copy log to clipboard
        function copyLog() {
            const logTextarea = document.getElementById('dataLog');
            logTextarea.select();
            logTextarea.setSelectionRange(0, 99999); // For mobile devices
            
            try {
                navigator.clipboard.writeText(logTextarea.value);
                showNotification('Data copied to clipboard', 'success');
            } catch (err) {
                console.error('Failed to copy: ', err);
                showNotification('Failed to copy data', 'error');
            }
        }
        
        // Show notification
        function showNotification(message, type) {
            const notification = document.getElementById('notification');
            notification.textContent = message;
            notification.className = 'notification show';
            
            // Set color based on type
            if (type === 'success') {
                notification.style.background = 'rgba(0, 255, 136, 0.2)';
                notification.style.borderColor = 'rgba(0, 255, 136, 0.5)';
            } else if (type === 'error') {
                notification.style.background = 'rgba(255, 64, 129, 0.2)';
                notification.style.borderColor = 'rgba(255, 64, 129, 0.5)';
            } else {
                notification.style.background = 'rgba(255, 255, 255, 0.1)';
                notification.style.borderColor = 'rgba(255, 255, 255, 0.2)';
            }
            
            setTimeout(() => {
                notification.classList.remove('show');
            }, 3000);
        }
        
        // Initialize on load
        window.addEventListener('load', function() {
            initSVG();
            connectEventSource();
            
            // Handle window resize
            window.addEventListener('resize', function() {
                initSVG();
                if (voltageData.length > 0) {
                    drawWaveform();
                    drawVoltageLevel();
                    updateCursor();
                }
            });
            
            // Auto-refresh connection every minute
            setInterval(() => {
                if (!eventSource || eventSource.readyState === EventSource.CLOSED) {
                    console.log('Reconnecting EventSource...');
                    connectEventSource();
                }
            }, 60000);
        });
    </script>
</body>
</html>
)=====";