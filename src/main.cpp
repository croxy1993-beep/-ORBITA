#include <QApplication>
#include <QWebEngineView>
#include <QWebChannel>
#include <QObject>
#include <QFile>
#include <QDir>
#include <QMessageBox>
#include <QSettings>
#include <QProcess>
#include <QCoreApplication>
#include <QTextStream>

class Bridge : public QObject {
    Q_OBJECT
public:
    explicit Bridge(QObject *parent = nullptr) : QObject(parent) {
        QSettings settings("HKEY_CURRENT_USER\\Software\\Valve\\Steam", QSettings::NativeFormat);
        steamPath = settings.value("SteamPath").toString().replace("/", "\\");
        if (steamPath.isEmpty()) steamPath = "C:\\Program Files (x86)\\Steam";
        luaDir = steamPath + "\\config\\lua";
    }

public slots:
    void runFix() {
        QProcess::execute("powershell", {"-Command", "New-NetFirewallRule -DisplayName 'ORBITA Game Allow' -Direction Inbound -Action Allow -ErrorAction SilentlyContinue"});
        QMessageBox::information(nullptr, "FIX Tamamlandı", "Güvenlik duvarı izinleri eklendi.");
    }

    void runBypass() {
        QString appDir = QCoreApplication::applicationDirPath();
        QStringList dlls = {"dwmapi.dll", "xinput1_4.dll", "OpenSteamTool.dll"};
        bool allCopied = true;
        for (const QString &dll : dlls) {
            QString src = appDir + "/" + dll;
            QString dest = steamPath + "/" + dll;
            if (QFile::exists(src)) {
                if (QFile::exists(dest)) QFile::remove(dest);
                if (!QFile::copy(src, dest)) allCopied = false;
            } else {
                allCopied = false;
            }
        }
        if (allCopied) {
            QMessageBox::information(nullptr, "BYPASS", "OpenSteamTool DLL'leri Steam klasörüne kopyalandı.\nSteam'i yeniden başlatın.");
        } else {
            QMessageBox::warning(nullptr, "BYPASS", "DLL dosyaları exe yanında bulunamadı.\nDLL'leri exe ile aynı klasöre koyun.");
        }
    }

    void addGame(const QString &appid) {
        QDir().mkpath(luaDir);
        QFile f(luaDir + "/" + appid + ".lua");
        if (f.open(QFile::WriteOnly | QFile::Text)) {
            QTextStream out(&f);
            out << "addappid(" << appid << ")\n";
            f.close();
            QMessageBox::information(nullptr, "Başarılı", "Oyun Lua'ya eklendi: " + appid);
        }
    }

private:
    QString steamPath;
    QString luaDir;
};

#include "main.moc"

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    app.setApplicationName("ORBITA");

    QWebEngineView view;
    view.setWindowTitle("ORBITA");
    view.resize(1450, 850);

    Bridge bridge;
    QWebChannel *channel = new QWebChannel(&view);
    channel->registerObject("qtBridge", &bridge);
    view.page()->setWebChannel(channel);

    view.load(QUrl("qrc:/orbita.html"));
    view.show();

    return app.exec();
}
