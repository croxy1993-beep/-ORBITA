#include <QApplication>
#include <QMainWindow>
#include <QWidget>
#include <QPushButton>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFrame>
#include <QMessageBox>
#include <QLineEdit>
#include <QListWidget>
#include <QFile>
#include <QDir>
#include <QTextStream>
#include <QSettings>
#include <QTimer>
#include <QProgressBar>

class Splash : public QWidget {
public:
    Splash() {
        setWindowFlags(Qt::FramelessWindowHint | Qt::WindowStaysOnTopHint);
        setAttribute(Qt::WA_TranslucentBackground);
        setFixedSize(600, 340);
        QVBoxLayout *l = new QVBoxLayout(this);
        QLabel *img = new QLabel;
        img->setPixmap(QPixmap(":/images/orbita_logo.png").scaled(560, 300, Qt::KeepAspectRatio, Qt::SmoothTransformation));
        img->setAlignment(Qt::AlignCenter);
        l->addWidget(img);
    }
};

class Orbita : public QMainWindow {
public:
    Orbita() {
        setWindowTitle("ORBITA");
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

        // SOL MENÜ
        QFrame *sidebar = new QFrame;
        sidebar->setFixedWidth(230);
        sidebar->setStyleSheet(
            "background:#080713;"
            "border:1px solid #48218d;"
            "border-radius:15px;"
        );

        QVBoxLayout *sideLayout = new QVBoxLayout(sidebar);

        QLabel *logo = new QLabel("◉ ORBITA");
        logo->setAlignment(Qt::AlignCenter);
        logo->setStyleSheet(
            "color:#c49aff;"
            "font-size:30px;"
            "font-weight:bold;"
            "padding:25px;"
            "border:none;"
        );
        sideLayout->addWidget(logo);

        QStringList menuItems = {
            "⌂  Ana Sayfa",
            "✦  Asistan",
            "▣  Ücretsiz Oyunlar",
            "◈  Otomatik Ekleme",
            "▤  Kütüphanem",
            "♡  Favoriler",
            "⚙  Ayarlar",
            "ⓘ  Hakkında"
        };

        for (const QString &item : menuItems) {
            QPushButton *button = new QPushButton(item);
            button->setMinimumHeight(48);
            button->setCursor(Qt::PointingHandCursor);
            button->setStyleSheet(
                "QPushButton {"
                "color:#ded1ff;"
                "background:transparent;"
                "border:none;"
                "text-align:left;"
                "padding-left:18px;"
                "font-size:14px;"
                "}"
                "QPushButton:hover {"
                "background:#28134b;"
                "border-radius:9px;"
                "color:white;"
                "}"
            );
            sideLayout->addWidget(button);
        }

        sideLayout->addStretch();

        QLabel *version = new QLabel("ORBITA v1.0");
        version->setAlignment(Qt::AlignCenter);
        version->setStyleSheet("color:#8066aa;padding:15px;border:none;");
        sideLayout->addWidget(version);

        // ANA ALAN
        QVBoxLayout *content = new QVBoxLayout;
        content->setSpacing(15);

        // ÜST BAR
        QHBoxLayout *topBar = new QHBoxLayout;

        QLabel *status = new QLabel("● SİSTEM ÇEVRİMİÇİ");
        status->setStyleSheet("color:#62ffb0;font-size:13px;padding:12px;");

        QPushButton *fixButton = new QPushButton("⚒  FIX");
        QPushButton *bypassButton = new QPushButton("◈  BYPASS");

        QString actionStyle =
            "QPushButton {"
            "background:#271047;"
            "color:#e5d1ff;"
            "border:1px solid #a45cff;"
            "border-radius:10px;"
            "padding:12px 24px;"
            "font-weight:bold;"
            "}"
            "QPushButton:hover {"
            "background:#7132c4;"
            "color:white;"
            "}";

        fixButton->setStyleSheet(actionStyle);
        bypassButton->setStyleSheet(actionStyle);
        fixButton->setCursor(Qt::PointingHandCursor);
        bypassButton->setCursor(Qt::PointingHandCursor);

        topBar->addWidget(status);
        topBar->addStretch();
        topBar->addWidget(fixButton);
        topBar->addWidget(bypassButton);

        // KARŞILAMA PANELİ
        QFrame *hero = new QFrame;
        hero->setMinimumHeight(220);
        hero->setStyleSheet(
            "QFrame {"
            "background:#100922;"
            "border:1px solid #7538c9;"
            "border-radius:18px;"
            "}"
        );

        QVBoxLayout *heroLayout = new QVBoxLayout(hero);

        QLabel *title = new QLabel("ORBITA");
        title->setAlignment(Qt::AlignCenter);
        title->setStyleSheet(
            "color:#d8b7ff;"
            "font-size:55px;"
            "font-weight:bold;"
            "letter-spacing:12px;"
            "border:none;"
        );

        QLabel *subtitle = new QLabel("OYUN FIRSATLARININ YENİ MERKEZİ");
        subtitle->setAlignment(Qt::AlignCenter);
        subtitle->setStyleSheet(
            "color:#a77be9;"
            "font-size:14px;"
            "letter-spacing:4px;"
            "border:none;"
        );

        heroLayout->addStretch();
        heroLayout->addWidget(title);
        heroLayout->addWidget(subtitle);
        heroLayout->addStretch();

        // APPID EKLEME ALANI
        QFrame *inputFrame = new QFrame;
        inputFrame->setStyleSheet("background:#0d0920;border:1px solid #6131a7;border-radius:14px;");
        QHBoxLayout *inputLayout = new QHBoxLayout(inputFrame);

        appIdEdit = new QLineEdit;
        appIdEdit->setPlaceholderText("AppID (örn: 990080)");
        depotEdit = new QLineEdit;
        depotEdit->setPlaceholderText("Depot Key (opsiyonel)");
        tokenEdit = new QLineEdit;
        tokenEdit->setPlaceholderText("Token (opsiyonel)");

        QString editStyle = "QLineEdit{background:#150b26;color:white;border:1px solid #48218d;border-radius:8px;padding:10px;} QLineEdit:focus{border:2px solid #a45cff;}";
        appIdEdit->setStyleSheet(editStyle);
        depotEdit->setStyleSheet(editStyle);
        tokenEdit->setStyleSheet(editStyle);

        QPushButton *addBtn = new QPushButton("Lua'ya Ekle");
        addBtn->setStyleSheet(actionStyle);
        addBtn->setCursor(Qt::PointingHandCursor);

        inputLayout->addWidget(appIdEdit);
        inputLayout->addWidget(depotEdit);
        inputLayout->addWidget(tokenEdit);
        inputLayout->addWidget(addBtn);

        // LUA LİSTESİ
        luaList = new QListWidget;
        luaList->setStyleSheet(
            "QListWidget{background:#0d0920;color:#ded1ff;border:1px solid #6131a7;border-radius:14px;padding:10px;}"
        );

        // ALT BİLGİ
        QLabel *footer = new QLabel("ORBITA  |  BEYOND THE ORDINARY");
        footer->setAlignment(Qt::AlignCenter);
        footer->setStyleSheet("color:#705b91;padding:10px;border:none;");

        content->addLayout(topBar);
        content->addWidget(hero);
        content->addWidget(inputFrame);
        content->addWidget(luaList, 1);
        content->addWidget(footer);

        mainLayout->addWidget(sidebar);
        mainLayout->addLayout(content);

        // BUTON BAĞLANTILARI
        connect(fixButton, &QPushButton::clicked, this, [this]() {
            QMessageBox::information(this, "ORBITA FIX", "Sistem kontrol edildi.\nLua dizini: " + luaDir);
        });

        connect(bypassButton, &QPushButton::clicked, this, [this]() {
            installBypass();
        });

        connect(addBtn, &QPushButton::clicked, this, [this]() {
            addAppId();
        });

        setStyleSheet("QMainWindow {background:#05030d;}");

        loadLua();
    }

private:
    QString steamPath;
    QString luaDir;
    QLineEdit *appIdEdit;
    QLineEdit *depotEdit;
    QLineEdit *tokenEdit;
    QListWidget *luaList;

    void addAppId() {
        QString appid = appIdEdit->text().trimmed();
        if (appid.isEmpty() || !appid.toLongLong()) {
            QMessageBox::warning(this, "Uyarı", "Geçerli bir AppID girin");
            return;
        }
        QDir().mkpath(luaDir);
        QFile f(luaDir + "/custom.lua");
        if (f.open(QFile::Append | QFile::Text)) {
            QTextStream out(&f);
            if (!depotEdit->text().isEmpty())
                out << "addappid(" << appid << ", 0, \"" << depotEdit->text() << "\")\n";
            else
                out << "addappid(" << appid << ")\n";
            if (!tokenEdit->text().isEmpty())
                out << "addtoken(" << appid << ", \"" << tokenEdit->text() << "\")\n";
            f.close();
            loadLua();
        } else {
            QMessageBox::critical(this, "Hata", "custom.lua yazılamadı. Yönetici olarak çalıştırın.");
        }
        appIdEdit->clear();
        depotEdit->clear();
        tokenEdit->clear();
    }

    void installBypass() {
        QDir().mkpath(luaDir);
        QFile f(luaDir + "/bypass.lua");
        if (f.open(QFile::WriteOnly | QFile::Text)) {
            QTextStream out(&f);
            out << "-- ORBITA bypass yapılandırması\n";
            out << "-- Örnek: Hogwarts Legacy\n";
            out << "addappid(990080)\n";
            f.close();
            loadLua();
            QMessageBox::information(this, "Bypass Kuruldu", "Bypass yapılandırması oluşturuldu.\nSteam'i yeniden başlatın.");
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

    Splash splash;
    splash.show();

    Orbita *window = new Orbita();

    QTimer::singleShot(1800, [&]() {
        window->show();
        splash.finish(window);
    });

    return app.exec();
}
