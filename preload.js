const { contextBridge, ipcRenderer } = require('electron');

contextBridge.exposeInMainWorld('qtBridge', {
  runFix: () => ipcRenderer.invoke('steam:fix'),
  runBypass: () => ipcRenderer.invoke('steam:bypass'),
  addGame: (appid) => ipcRenderer.invoke('steam:addGame', appid)
});
