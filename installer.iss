[Setup]
AppName=ORBITA
AppVersion=1.0
DefaultDirName={autopf}\ORBITA
DefaultGroupName=ORBITA
OutputDir=dist
OutputBaseFilename=ORBITA-Setup
Compression=lzma
SolidCompression=yes
WizardStyle=modern

[Files]
Source: "dist\ORBITA\*"; DestDir: "{app}"; Flags: ignoreversion recursesubdirs createallsubdirs

[Icons]
Name: "{group}\ORBITA"; Filename: "{app}\ORBITA.exe"
Name: "{commondesktop}\ORBITA"; Filename: "{app}\ORBITA.exe"
