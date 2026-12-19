const { app, BrowserWindow, ipcMain } = require('electron');
const path = require('path');
const fs = require('fs');
const { execSync } = require('child_process');

function getSteamPath() {
  try {
    const out = execSync('reg query "HKCU\\Software\\Valve\\Steam" /v SteamPath', { encoding: 'utf8' });
    const m = out.match(/SteamPath\s+REG_SZ\s+(.+)/);
    if (m) return m[1].trim().replace(/\//g, '\\');
  } catch (e) {}
  return 'C:\\Program Files (x86)\\Steam';
}

function createWindow() {
  const win = new BrowserWindow({
    width: 1450,
    height: 850,
    minWidth: 1100,
    minHeight: 700,
    title: 'ORBITA',
    backgroundColor: '#05030b',
    webPreferences: {
      preload: path.join(__dirname, 'preload.js'),
      contextIsolation: true,
      nodeIntegration: false
    }
  });
  win.loadFile(path.join(__dirname, 'renderer', 'index.html'));
  win.setMenuBarVisibility(false);
}

app.whenReady().then(createWindow);

ipcMain.handle('steam:fix', async () => {
  try {
    execSync('powershell -Command "New-NetFirewallRule -DisplayName \'ORBITA Game Allow\' -Direction Inbound -Action Allow -ErrorAction SilentlyContinue"');
    return { ok: true, message: 'Güvenlik duvarı izinleri eklendi.' };
  } catch (e) {
    return { ok: false, message: e.message };
  }
});

ipcMain.handle('steam:bypass', async () => {
  const steamPath = getSteamPath();
  const appDir = path.dirname(app.getPath('exe'));
  const dllDir = path.join(appDir, 'bypass');
  const dlls = ['dwmapi.dll', 'xinput1_4.dll', 'OpenSteamTool.dll'];
  let copied = 0;
  for (const dll of dlls) {
    const src = path.join(dllDir, dll);
    const dest = path.join(steamPath, dll);
    if (fs.existsSync(src)) {
      try { fs.copyFileSync(src, dest); copied++; } catch (e) {}
    }
  }
  return {
    ok: copied === dlls.length,
    message: copied === dlls.length
      ? 'OpenSteamTool DLL\'leri Steam klasörüne kopyalandı. Steam\'i yeniden başlatın.'
      : `Sadece ${copied}/${dlls.length} DLL kopyalandı. bypass klasörünü kontrol edin.`
  };
});

ipcMain.handle('steam:addGame', async (event, appid) => {
  const steamPath = getSteamPath();
  const luaDir = path.join(steamPath, 'config', 'lua');
  fs.mkdirSync(luaDir, { recursive: true });
  const file = path.join(luaDir, `${appid}.lua`);
  fs.writeFileSync(file, `addappid(${appid})\n`, 'utf8');
  return { ok: true, message: `Oyun Lua'ya eklendi: ${appid}` };
});
