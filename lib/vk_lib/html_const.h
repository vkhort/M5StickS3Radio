#ifndef HTML_CONST_H
#define HTML_CONST_H

static const char HTML_HEADER[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="ru">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>M5Stick Radio</title>
    <style>
        * { margin: 0; padding: 0; box-sizing: border-box; }
        body {
            font-family: 'Segoe UI', -apple-system, sans-serif;
            background: linear-gradient(135deg, #1a1a2e 0%, #16213e 100%);
            min-height: 100vh;
            color: white;
            padding: 16px;
        }
        .container {
            max-width: 500px;
            margin: 0 auto;
            background: rgba(22, 33, 62, 0.95);
            border-radius: 20px;
            padding: 24px;
            box-shadow: 0 10px 30px rgba(0,0,0,0.3);
        }
        h1 { text-align: center; color: #4CAF50; font-size: 1.7em; margin-bottom: 4px; }
        .subtitle { text-align: center; color: #888; margin-bottom: 18px; font-size: 0.9em; }
        .section-title {
            color: #4CAF50;
            border-bottom: 1px solid #4CAF50;
            padding-bottom: 4px;
            margin: 18px 0 12px 0;
            font-size: 1.05em;
        }
        input[type="text"], input[type="password"] {
            width: 100%;
            padding: 8px 10px;
            border-radius: 8px;
            border: 1px solid #4CAF50;
            background: #0f3460;
            color: white;
            font-size: 0.92em;
            outline: none;
        }
        .net-row {
            display: grid;
            grid-template-columns: 18px 1fr 1fr;
            gap: 6px;
            align-items: center;
            margin-bottom: 8px;
        }
        .net-idx { font-size: 0.85em; color: #4CAF50; font-weight: bold; text-align: center; }
        .password-wrapper { position: relative; display: flex; align-items: center; }
        .password-wrapper input { padding-right: 32px; }
        .toggle-password {
            position: absolute;
            right: 6px;
            background: none;
            border: none;
            color: #4CAF50;
            cursor: pointer;
            font-size: 15px;
            padding: 0;
            min-width: auto;
            flex: 0 0 auto;
        }
        input[type="range"].vol-slider {
            width: 100%;
            -webkit-appearance: none;
            background: #0f3460;
            height: 8px;
            border-radius: 5px;
            outline: none;
            border: 1px solid #4CAF50;
        }
        input[type="range"].vol-slider::-webkit-slider-thumb {
            -webkit-appearance: none;
            background: #4CAF50;
            width: 20px;
            height: 20px;
            border-radius: 50%;
            cursor: pointer;
        }
        .btn-group { display: flex; gap: 10px; margin-top: 12px; flex-wrap: wrap; justify-content: center; }
        button {
            flex: 1;
            background: #4CAF50;
            color: white;
            border: none;
            padding: 11px 16px;
            border-radius: 8px;
            cursor: pointer;
            font-size: 0.98em;
            min-width: 80px;
        }
        button:hover { background: #45a049; }
        button:disabled { opacity: 0.5; cursor: not-allowed; }
        button.danger { background: #dc3545; }
        button.danger:hover { background: #c82333; }
        button.load { background: #ffc107; color: #1a1a2e; }
        .status {
            margin-top: 14px;
            padding: 9px;
            border-radius: 8px;
            text-align: center;
            font-size: 0.9em;
            background: rgba(255, 255, 255, 0.05);
            color: #aaa;
            border: 1px solid #2a3a5a;
            min-height: 20px;
        }
        .status.info { color: #4CAF50; border-color: #4CAF50; background: rgba(76, 175, 80, 0.1); }
        .status.error { color: #f44336; border-color: #f44336; background: rgba(244, 67, 54, 0.1); }
        .station-row { display: flex; gap: 6px; margin-bottom: 6px; align-items: center; }
        .station-label { color: #888; min-width: 22px; font-size: 0.8em; text-align: right; }
        .station-name { flex: 0 0 32%; }
        .station-url { flex: 1; }
        .stations-scroll { max-height: 160px; overflow-y: auto; padding-right: 4px; }
    </style>
</head>
<body>
    <div class="container">
        <h1>M5Stick Radio</h1>
)rawliteral";

static const char HTML_AP_BODY[] PROGMEM = R"rawliteral(
        <div class="section-title">Сети Wi-Fi (1 → 3)</div>
        <div class="net-row">
            <span class="net-idx">1</span>
            <input type="text" id="ssid0" placeholder="SSID 1" value="{SSID0}">
            <div class="password-wrapper">
                <input type="password" id="pass0" placeholder="Пароль 1" value="{PASS0}">
                <button type="button" class="toggle-password" onclick="togglePass('pass0', this)">👁</button>
            </div>
        </div>
        <div class="net-row">
            <span class="net-idx">2</span>
            <input type="text" id="ssid1" placeholder="SSID 2" value="{SSID1}">
            <div class="password-wrapper">
                <input type="password" id="pass1" placeholder="Пароль 2" value="{PASS1}">
                <button type="button" class="toggle-password" onclick="togglePass('pass1', this)">👁</button>
            </div>
        </div>
        <div class="net-row">
            <span class="net-idx">3</span>
            <input type="text" id="ssid2" placeholder="SSID 3" value="{SSID2}">
            <div class="password-wrapper">
                <input type="password" id="pass2" placeholder="Пароль 3" value="{PASS2}">
                <button type="button" class="toggle-password" onclick="togglePass('pass2', this)">👁</button>
            </div>
        </div>

        <div class="btn-group">
            <button class="load" onclick="loadConfig()">Read</button>
            <button onclick="saveConfig()">Save</button>
        </div>
        <div id="status" class="status"></div>
)rawliteral";

static const char HTML_STA_BODY[] PROGMEM = R"rawliteral(
        <div class="subtitle">Radio Control</div>
        <div class="section-title">Player</div>
        <div class="btn-group">
            <button id="btnPlay" onclick="sendCommand('toggle')">Play</button>
            <button id="btnStop" class="danger" onclick="sendCommand('toggle')" disabled>Stop</button>
        </div>

        <div style="display: flex; align-items: center; gap: 10px; flex-wrap: wrap; padding: 10px 0;">
            <div style="display: flex; align-items: center; gap: 6px; flex: 1;">
                <span style="color:#888; font-size:0.9em;">Station</span>
                <button onclick="changeStation(-1)" style="min-width:30px; flex:0 0 auto; padding:4px 8px;">◀</button>
                <span id="stationDisplay" style="min-width:24px; text-align:center; font-weight:bold; color:#4CAF50;">{CURRENT_STATION}</span>
                <button onclick="changeStation(1)" style="min-width:30px; flex:0 0 auto; padding:4px 8px;">▶</button>
                <span id="stationNameDisplay" style="font-size:0.9em; color:#4CAF50;">{CURRENT_STATION_NAME}</span>
            </div>
            <div style="display: flex; align-items: center; gap: 8px; flex: 1;">
                <span style="color:#888; font-size:0.9em;">Vol</span>
                <input type="range" min="0" max="9" value="{VOLUME}" id="volumeSlider" class="vol-slider"
                       oninput="document.getElementById('volumeDisplay').textContent=this.value; updateVolume(this.value);"
                       style="flex: 1; min-width: 80px;">
                <span id="volumeDisplay" style="min-width:20px; text-align:center; font-weight:bold; color:#4CAF50;">{VOLUME}</span>
            </div>
        </div>

        <div class="section-title">Stations (10)</div>
        <div class="stations-scroll" id="stationsContainer"></div>
)rawliteral";

static const char HTML_SCRIPT[] PROGMEM = R"rawliteral(
    </div>
    <script>
        function setStatus(msg, type) {
            const d = document.getElementById('status');
            if (!d) return;
            d.textContent = msg;
            d.className = 'status' + (type ? ' ' + type : '');
        }

        function togglePass(id, btn) {
            const inp = document.getElementById(id);
            if (!inp) return;
            if (inp.type === 'password') { inp.type = 'text'; btn.textContent = '🙈'; }
            else { inp.type = 'password'; btn.textContent = '👁'; }
        }

        function updateButtons(isPlaying) {
            const bp = document.getElementById('btnPlay');
            const bs = document.getElementById('btnStop');
            if (bp) bp.disabled = isPlaying;
            if (bs) bs.disabled = !isPlaying;
        }

        async function sendCommand(cmd) {
            setStatus('⏳ ' + cmd + '...', 'info');
            try {
                const r = await fetch('/cmd?action=' + cmd);
                if (r.ok) { setStatus('✅ ' + cmd + ' done', 'info'); updateState(); }
                else setStatus('❌ Error', 'error');
            } catch(e) { setStatus('❌ ' + e.message, 'error'); }
        }

        async function updateState() {
            try {
                const r = await fetch('/state');
                if (r.ok) {
                    const d = await r.json();
                    document.getElementById('stationDisplay').textContent = d.currentStation ?? 0;
                    document.getElementById('stationNameDisplay').textContent = d.stationName ?? '---';
                    document.getElementById('volumeDisplay').textContent = d.volume ?? 0;
                    document.getElementById('volumeSlider').value = d.volume ?? 0;
                    updateButtons(d.isPlaying ?? false);
                }
            } catch(e) {}
        }

        function generateStationsUI() {
            const c = document.getElementById('stationsContainer');
            if (!c) return;
            let html = '';
            for (let i = 0; i < 10; i++) {
                html += `<div class="station-row">
                    <span class="station-label">${i}.</span>
                    <input type="text" class="station-name" id="st_name_${i}" placeholder="Station ${i}">
                    <input type="text" class="station-url" id="st_url_${i}" placeholder="URL">
                </div>`;
            }
            c.innerHTML = html;
        }

        async function loadConfig() {
            try {
                const r = await fetch('/config');
                if (r.ok) {
                    const d = await r.json();
                    for (let i = 0; i < 3; i++) {
                        if (document.getElementById('ssid' + i)) document.getElementById('ssid' + i).value = d['ssid' + i] || '';
                        if (document.getElementById('pass' + i)) document.getElementById('pass' + i).value = d['pass' + i] || '';
                    }
                    if (d.stations && document.getElementById('stationsContainer')) {
                        for (let i = 0; i < 10 && i < d.stations.length; i++) {
                            document.getElementById('st_name_' + i).value = d.stations[i].name || '';
                            document.getElementById('st_url_' + i).value = d.stations[i].url || '';
                        }
                    }
                    setStatus('Loaded from device', 'info');
                }
            } catch(e) { setStatus('Load error: ' + e.message, 'error'); }
        }

        async function saveConfig() {
            setStatus('Saving...', 'info');
            const formData = new URLSearchParams();
            for (let i = 0; i < 3; i++) {
                const s = document.getElementById('ssid' + i);
                const p = document.getElementById('pass' + i);
                formData.append('ssid' + i, s ? s.value.trim() : '');
                formData.append('pass' + i, p ? p.value : '');
            }
            if (document.getElementById('stationsContainer')) {
                for (let i = 0; i < 10; i++) {
                    formData.append('stationName[' + i + ']', document.getElementById('st_name_' + i).value.trim());
                    formData.append('stationURL[' + i + ']', document.getElementById('st_url_' + i).value.trim());
                }
                formData.append('volume', document.getElementById('volumeSlider').value);
                formData.append('currentStation', document.getElementById('stationDisplay').textContent);
            }
            try {
                const r = await fetch('/save_config', {
                    method: 'POST',
                    headers: { 'Content-Type': 'application/x-www-form-urlencoded' },
                    body: formData
                });
                if (r.ok) setStatus('Saved!', 'info');
                else setStatus('Save error: ' + r.status, 'error');
            } catch(e) { setStatus('Error: ' + e.message, 'error'); }
        }

        function changeStation(delta) {
            let cur = parseInt(document.getElementById('stationDisplay').textContent) || 0;
            let nxt = (cur + delta + 10) % 10;
            document.getElementById('stationDisplay').textContent = nxt;
            sendCommand(delta > 0 ? 'next' : 'prev');
        }

        async function updateVolume(val) {
            const fd = new URLSearchParams();
            fd.append('volume', val);
            await fetch('/volume', { method: 'POST', body: fd });
        }

        window.addEventListener('DOMContentLoaded', function() {
            if (document.getElementById('stationsContainer')) {
                generateStationsUI();
                updateState();
                loadConfig();
                setInterval(updateState, 3000);
            }
        });
    </script>
</body>
</html>
)rawliteral";

#endif // HTML_CONST_H
