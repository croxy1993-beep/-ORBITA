#include <QApplication>
#include <QMainWindow>
#include <QWidget>
#include <QPushButton>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QScrollArea>
#include <QFrame>
#include <QMessageBox>
#include <QLineEdit>
#include <QListWidget>
#include <QFile>
#include <QDir>
#include <QTextStream>
#include <QSettings>
#include <QNetworkAccessManager>
#include <QNetworkRequest>
#include <QNetworkReply>
#include <QUrl>
#include <QProcess>
#include <QCoreApplication>

struct Game {
    QString name;
    QString appid;
    QString category;
};

class Orbita : public QMainWindow {
public:
    Orbita() {
        setWindowTitle("ORBITA - Senin Oyun Dünyan");
        resize(1450, 850);
        setMinimumSize(1100, 700);

        // Steam yolunu bul
        QSettings settings("HKEY_CURRENT_USER\\Software\\Valve\\Steam", QSettings::NativeFormat);
        steamPath = settings.value("SteamPath").toString().replace("/", "\\");
        if (steamPath.isEmpty()) steamPath = "C:\\Program Files (x86)\\Steam";
        luaDir = steamPath + "\\config\\lua";

        QWidget *central = new QWidget;
        setCentralWidget(central);

        QHBoxLayout *mainLayout = new QHBoxLayout(central);
        mainLayout->setContentsMargins(15, 15, 15, 15);
        mainLayout->setSpacing(15);

        // ================= SOL MENÜ =================
        QFrame *sidebar = new QFrame;
        sidebar->setFixedWidth(230);
        sidebar->setStyleSheet("background:#080713;border:1px solid #48218d;border-radius:15px;");

        QVBoxLayout *sideLayout = new QVBoxLayout(sidebar);

        QLabel *logo = new QLabel("◉ ORBITA");
        logo->setAlignment(Qt::AlignCenter);
        logo->setStyleSheet("color:#c49aff;font-size:28px;font-weight:bold;padding:25px;border:none;");
        sideLayout->addWidget(logo);

        QStringList menuItems = {
            "⌂  Ana Sayfa", "✦  Asistan", "▣  Ücretsiz Oyunlar",
            "◈  Otomatik Ekleme", "▤  Kütüphanem", "♡  Favoriler",
            "⚙  Ayarlar", "ⓘ  Hakkında"
        };

        for (const QString &item : menuItems) {
            QPushButton *button = new QPushButton(item);
            button->setMinimumHeight(45);
            button->setCursor(Qt::PointingHandCursor);
            button->setStyleSheet(
                "QPushButton {color:#ded1ff;background:transparent;border:none;text-align:left;padding-left:18px;font-size:14px;}"
                "QPushButton:hover {background:#28134b;border-radius:9px;color:white;}"
            );
            sideLayout->addWidget(button);
        }
        sideLayout->addStretch();

        QLabel *version = new QLabel("ORBITA v1.0");
        version->setAlignment(Qt::AlignCenter);
        version->setStyleSheet("color:#8066aa;padding:15px;border:none;");
        sideLayout->addWidget(version);

        // ================= ANA ALAN =================
        QVBoxLayout *content = new QVBoxLayout;
        content->setSpacing(15);

        // ÜST BAR
        QHBoxLayout *topBar = new QHBoxLayout;
        QLabel *status = new QLabel("● SİSTEM ÇEVRİMİÇİ");
        status->setStyleSheet("color:#62ffb0;font-size:13px;padding:12px;");

        QPushButton *fixButton = new QPushButton("⚒  FIX");
        QPushButton *bypassButton = new QPushButton("◈  BYPASS");

        QString actionStyle =
            "QPushButton {background:#271047;color:#e5d1ff;border:1px solid #a45cff;border-radius:10px;padding:12px 24px;font-weight:bold;}"
            "QPushButton:hover {background:#7132c4;color:white;}";
        fixButton->setStyleSheet(actionStyle);
        bypassButton->setStyleSheet(actionStyle);

        topBar->addWidget(status);
        topBar->addStretch();
        topBar->addWidget(fixButton);
        topBar->addWidget(bypassButton);

        // HERO ALANI
        QFrame *hero = new QFrame;
        hero->setMinimumHeight(200);
        hero->setStyleSheet("QFrame {background:#100922;border:1px solid #7538c9;border-radius:18px;}");
        QVBoxLayout *heroLayout = new QVBoxLayout(hero);
        QLabel *title = new QLabel("ORBITA");
        title->setAlignment(Qt::AlignCenter);
        title->setStyleSheet("color:#d8b7ff;font-size:48px;font-weight:bold;letter-spacing:10px;border:none;");
        QLabel *subtitle = new QLabel("OYUN FIRSATLARININ YENİ MERKEZİ");
        subtitle->setAlignment(Qt::AlignCenter);
        subtitle->setStyleSheet("color:#a77be9;font-size:13px;letter-spacing:3px;border:none;");
        heroLayout->addStretch();
        heroLayout->addWidget(title);
        heroLayout->addWidget(subtitle);
        heroLayout->addStretch();

        // KATEGORİLER
        QHBoxLayout *catLayout = new QHBoxLayout;
        QStringList categories = {"Tümü", "Aksiyon", "Macera", "RPG", "Online", "Yarış"};
        for (const QString &cat : categories) {
            QPushButton *catBtn = new QPushButton(cat);
            catBtn->setStyleSheet(
                "QPushButton {background:#150b26;color:#a78bfa;border:1px solid #3b1d6e;border-radius:8px;padding:6px 14px;}"
                "QPushButton:hover {background:#3b1d6e;color:white;}"
            );
            catLayout->addWidget(catBtn);
        }
        catLayout->addStretch();

        // OYUN VİTRİNİ
        QScrollArea *scroll = new QScrollArea;
        scroll->setWidgetResizable(true);
        scroll->setStyleSheet("QScrollArea {background:transparent;border:none;}");
        QWidget *cardContainer = new QWidget;
        QHBoxLayout *cardLayout = new QHBoxLayout(cardContainer);

        QList<Game> games = {
            {"Cyberpunk 2077", "1091500", "RPG"},
            {"Red Dead Redemption 2", "1174180", "Aksiyon"},
            {"Grand Theft Auto V", "271590", "Aksiyon"},
            {"Elden Ring", "1245620", "RPG"},
            {"Forza Horizon 5", "1551360", "Yarış"},
            {"Rust", "252490", "Online"},
            {"Hogwarts Legacy", "990080", "Macera"}
        };

        for (const Game &g : games) {
            QFrame *card = new QFrame;
            card->setFixedSize(200, 260);
            card->setStyleSheet("QFrame {background:#150b26;border:1px solid #2d1b4e;border-radius:12px;}");
            QVBoxLayout *cl = new QVBoxLayout(card);

            QLabel *img = new QLabel("🎮");
            img->setAlignment(Qt::AlignCenter);
            img->setStyleSheet("font-size:48px;background:#2a1a4a;border-radius:8px;padding:20px;");

            QLabel *name = new QLabel(g.name);
            name->setStyleSheet("color:white;font-weight:bold;font-size:13px;");
            name->setWordWrap(true);

            QLabel *cat = new QLabel(g.category);
            cat->setStyleSheet("color:#22c55e;font-size:11px;");

            QPushButton *addBtn = new QPushButton("Kütüphaneme Ekle");
            addBtn->setStyleSheet("QPushButton {background:#7c3aed;color:white;border:none;border-radius:6px;padding:6px;font-size:11px;}");
            connect(addBtn, &QPushButton::clicked, this, [this, g]() { addGameToLibrary(g.appid, g.name); });

            cl->addWidget(img);
            cl->addWidget(name);
            cl->addWidget(cat);
            cl->addWidget(addBtn);
            cardLayout->addWidget(card);
        }
        cardLayout->addStretch();
        scroll->setWidget(cardContainer);

        // LUA LİSTESİ
        luaList = new QListWidget;
        luaList->setStyleSheet("QListWidget{background:#0d0920;color:#ded1ff;border:1px solid #6131a7;border-radius:14px;padding:10px;}");

        content->addLayout(topBar);
        content->addWidget(hero);
        content->addLayout(catLayout);
        content->addWidget(scroll, 1);
        content->addWidget(luaList, 1);

        mainLayout->addWidget(sidebar);
        mainLayout->addLayout(content);

        // BUTON BAĞLANTILARI
        connect(fixButton, &QPushButton::clicked, this, [this]() { doFix(); });
        connect(bypassButton, &QPushButton::clicked, this, [this]() { installOpenSteamTool(); });

        setStyleSheet("QMainWindow {background:#05030d;}");
        loadLua();
    }

private:
    QString steamPath;
    QString luaDir;
    QListWidget *luaList;
    QNetworkAccessManager *manager = new QNetworkAccessManager(this);

    // Oyunu kütüphaneye ekle
    void addGameToLibrary(const QString &appid, const QString &name) {
        QDir().mkpath(luaDir);

        QString apiUrl = QString("https://manifesthub.trionine.com/api/download/%1").arg(appid);
        QNetworkRequest request(QUrl(apiUrl));
        request.setHeader(QNetworkRequest::UserAgentHeader, "Mozilla/5.0");

        QNetworkReply *reply = manager->get(request);

        connect(reply, &QNetworkReply::finished, this, [this, reply, appid, name]() {
            if (reply->error() == QNetworkReply::NoError) {
                QByteArray data = reply->readAll();
                QFile f(luaDir + "/" + appid + ".lua");
                if (f.open(QFile::WriteOnly | QFile::Text)) {
                    f.write(data);
                    f.close();
                    loadLua();
                    QMessageBox::information(this, "Başarılı", name + " kütüphaneye eklendi!\nSteam'i yeniden başlatın.");
                }
            } else {
                QFile f(luaDir + "/" + appid + ".lua");
                if (f.open(QFile::WriteOnly | QFile::Text)) {
                    QTextStream out(&f);
                    out << "addappid(" << appid << ")\n";
                    f.close();
                    loadLua();
                    QMessageBox::information(this, "Eklendi", name + " için basit Lua yazıldı.");
                }
            }
            reply->deleteLater();
        });
    }

    // FIX butonu
    void doFix() {
        QProcess::execute("powershell", {"-Command", "New-NetFirewallRule -DisplayName 'ORBITA Game Allow' -Direction Inbound -Action Allow -ErrorAction SilentlyContinue"});
        QMessageBox::information(this, "FIX Tamamlandı", "Güvenlik duvarı izinleri eklendi.");
    }

    // BYPASS butonu
    void installOpenSteamTool() {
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
            QMessageBox::information(this, "BYPASS", "OpenSteamTool DLL'leri Steam klasörüne kopyalandı.\nSteam'i yeniden başlatın.");
        } else {
            QMessageBox::warning(this, "BYPASS", "Bazı DLL'ler uygulama yanında bulunamadı.\nLütfen dwmapi.dll, xinput1_4.dll ve OpenSteamTool.dll dosyalarını exe'nin yanına koyun.");
        }
    }

    void loadLua() {
        luaList->clear();
        QDir dir(luaDir);
        if (!dir.exists()) {
            luaList->addItem("# Lua dizini bulunamadı: " + luaDir);
            return;
        }
        for (const auto &info : dir.entryInfoList({"*.lua"}, QDir::Files)) {
            QFile f(info.absoluteFilePath());
            if (f.open(QFile::ReadOnly)) {
                luaList->addItem("── " + info.fileName() + " ──");
                for (const QString &line : QString::fromUtf8(f.readAll()).split('\n')) {
                    if (!line.trimmed().isEmpty())
                        luaList->addItem(line);
                }
            }
        }
    }
};

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    app.setApplicationName("ORBITA");
    Orbita window;
    window.show();
    return app.exec();
}
