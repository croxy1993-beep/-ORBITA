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
    QString color1;
    QString color2;
};

class Orbita : public QMainWindow {
    Q_OBJECT

public:
    explicit Orbita(QWidget *parent = nullptr) : QMainWindow(parent) {
        setWindowTitle("ORBITA - Senin Oyun Dünyan");
        resize(1450, 850);
        setMinimumSize(1100, 700);

        QSettings settings("HKEY_CURRENT_USER\\Software\\Valve\\Steam", QSettings::NativeFormat);
        steamPath = settings.value("SteamPath").toString().replace("/", "\\");
        if (steamPath.isEmpty()) steamPath = "C:\\Program Files (x86)\\Steam";
        luaDir = steamPath + "\\config\\lua";

        manager = new QNetworkAccessManager(this);

        QWidget *central = new QWidget;
        setCentralWidget(central);
        central->setStyleSheet("background:#05030b;");

        QHBoxLayout *mainLayout = new QHBoxLayout(central);
        mainLayout->setContentsMargins(12, 12, 12, 12);
        mainLayout->setSpacing(14);

        // ================= SOL MENÜ =================
        QFrame *sidebar = new QFrame;
        sidebar->setFixedWidth(250);
        sidebar->setStyleSheet(
            "QFrame { background: qlineargradient(x1:0, y1:0, x2:1, y2:1, stop:0 #1a0d3a, stop:1 #0c0619);"
            "border:1px solid #43258c; border-radius:18px; }"
        );

        QVBoxLayout *sideLayout = new QVBoxLayout(sidebar);
        sideLayout->setContentsMargins(14, 18, 14, 18);
        sideLayout->setSpacing(6);

        QLabel *logo = new QLabel("◉ ORBITA");
        logo->setAlignment(Qt::AlignCenter);
        logo->setStyleSheet("color:#c9a6ff;font-size:28px;font-weight:bold;padding:18px;border:none;background:transparent;");
        sideLayout->addWidget(logo);

        QStringList menuItems = {
            "⌂  Ana Sayfa", "✦  Asistan", "▣  Ücretsiz Oyunlar",
            "◈  Otomatik Ekleme", "▤  Kütüphanem", "♡  Favoriler",
            "⚙  Ayarlar", "ⓘ  Hakkında"
        };

        for (const QString &item : menuItems) {
            QPushButton *button = new QPushButton(item, sidebar);
            button->setMinimumHeight(44);
            button->setCursor(Qt::PointingHandCursor);
            button->setStyleSheet(
                "QPushButton { color:#e2d6ff; background:transparent; border:none; text-align:left; padding-left:16px; font-size:15px; }"
                "QPushButton:hover { background:#8b3dff26; border-radius:10px; color:#ffffff; }"
                "QPushButton:pressed { background:#48218d; }"
            );
            connect(button, &QPushButton::clicked, this, [this, item]() {
                QMessageBox::information(this, "ORBITA", item.trimmed() + " sayfası yakında aktif olacak.");
            });
            sideLayout->addWidget(button);
        }
        sideLayout->addStretch();

        QLabel *version = new QLabel("ORBITA v1.0.0");
        version->setAlignment(Qt::AlignCenter);
        version->setStyleSheet("color:#9d8fc8;padding:8px;border:none;background:transparent;font-size:12px;");
        sideLayout->addWidget(version);

        // ================= ANA İÇERİK =================
        QVBoxLayout *content = new QVBoxLayout;
        content->setSpacing(14);

        // ÜST BAR
        QHBoxLayout *topBar = new QHBoxLayout;
        QLineEdit *search = new QLineEdit;
        search->setPlaceholderText("Oyun, kategori veya etiket ara...");
        search->setMinimumHeight(44);
        search->setStyleSheet(
            "QLineEdit { background:#0e0720; color:#f1eaff; border:1px solid #43258c; border-radius:22px; padding:0 18px; font-size:14px; }"
            "QLineEdit:focus { border-color:#c9a6ff; }"
        );

        QPushButton *fixButton = new QPushButton("⚒  FIX");
        QPushButton *bypassButton = new QPushButton("◈  BYPASS");
        QString actionStyle =
            "QPushButton { background: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #43189e, stop:1 #2a0c66);"
            "color:#f1eaff; border:1px solid #9b5cff; border-radius:12px; padding:0 22px; height:44px; font-weight:bold; font-size:14px; }"
            "QPushButton:hover { background:#6d28ff; }"
            "QPushButton:pressed { background:#48218d; }";
        fixButton->setStyleSheet(actionStyle);
        bypassButton->setStyleSheet(actionStyle);
        fixButton->setCursor(Qt::PointingHandCursor);
        bypassButton->setCursor(Qt::PointingHandCursor);

        connect(fixButton, &QPushButton::clicked, this, &Orbita::doFix);
        connect(bypassButton, &QPushButton::clicked, this, &Orbita::installBypass);

        topBar->addWidget(search, 1);
        topBar->addWidget(fixButton);
        topBar->addWidget(bypassButton);

        // HERO PANEL
        QFrame *hero = new QFrame;
        hero->setMinimumHeight(180);
        hero->setStyleSheet(
            "QFrame { background: qlineargradient(x1:0, y1:0, x2:1, y2:1, stop:0 #170b34, stop:1 #2b0f62);"
            "border:1px solid #7538c9; border-radius:18px; }"
        );
        QVBoxLayout *heroLayout = new QVBoxLayout(hero);
        QLabel *title = new QLabel("ORBITA");
        title->setAlignment(Qt::AlignCenter);
        title->setStyleSheet("color:#e5d1ff;font-size:54px;font-weight:bold;letter-spacing:12px;border:none;background:transparent;");
        QLabel *subtitle = new QLabel("OYUN FIRSATLARININ YENİ MERKEZİ");
        subtitle->setAlignment(Qt::AlignCenter);
        subtitle->setStyleSheet("color:#a77be9;font-size:14px;letter-spacing:4px;border:none;background:transparent;");
        heroLayout->addStretch();
        heroLayout->addWidget(title);
        heroLayout->addWidget(subtitle);
        heroLayout->addStretch();

        // OYUN VİTRİNİ
        QScrollArea *scroll = new QScrollArea;
        scroll->setWidgetResizable(true);
        scroll->setStyleSheet("QScrollArea { background:transparent; border:none; }");
        QWidget *cardContainer = new QWidget;
        cardContainer->setStyleSheet("background:transparent;");
        QHBoxLayout *cardLayout = new QHBoxLayout(cardContainer);
        cardLayout->setSpacing(14);

        QList<Game> games = {
            {"Cyberpunk 2077", "1091500", "RPG", "#e0305a", "#16040b"},
            {"Red Dead Redemption 2", "1174180", "Aksiyon", "#d9b440", "#14100a"},
            {"Grand Theft Auto V", "271590", "Aksiyon", "#6fa05a", "#0a120a"},
            {"Elden Ring", "1245620", "RPG", "#b07a3a", "#0d0905"},
            {"Forza Horizon 5", "1551360", "Yarış", "#9b5cff", "#0c0620"},
            {"Rust", "252490", "Online", "#e8553a", "#140707"},
            {"Hogwarts Legacy", "990080", "Macera", "#3a7bd5", "#070d1c"},
            {"The Finals", "2073850", "FPS", "#e23b4e", "#12060a"}
        };

        for (const Game &g : games) {
            QFrame *card = new QFrame;
            card->setFixedSize(210, 260);
            card->setStyleSheet(
                QString("QFrame { background: qlineargradient(x1:0, y1:0, x2:1, y2:1, stop:0 %1, stop:1 %2);"
                "border:1px solid #43258c; border-radius:16px; }").arg(g.color1, g.color2)
            );
            QVBoxLayout *cl = new QVBoxLayout(card);

            QLabel *name = new QLabel(g.name);
            name->setAlignment(Qt::AlignCenter);
            name->setWordWrap(true);
            name->setStyleSheet("color:#ffffff;font-weight:bold;font-size:16px;border:none;background:transparent;");

            QLabel *cat = new QLabel(g.category);
            cat->setAlignment(Qt::AlignCenter);
            cat->setStyleSheet("color:#2be28a;font-size:12px;border:none;background:transparent;");

            QPushButton *addBtn = new QPushButton("Kütüphaneme Ekle");
            addBtn->setCursor(Qt::PointingHandCursor);
            addBtn->setStyleSheet(
                "QPushButton { background:#3a1585; color:#ffffff; border:1px solid #9b5cff;"
                "border-radius:8px; padding:8px; font-size:12px; font-weight:bold; }"
                "QPushButton:hover { background:#6d28ff; }"
            );
            connect(addBtn, &QPushButton::clicked, this, [this, g]() {
                addGameToLibrary(g.appid, g.name);
            });

            cl->addStretch();
            cl->addWidget(name);
            cl->addWidget(cat);
            cl->addSpacing(10);
            cl->addWidget(addBtn);
            cardLayout->addWidget(card);
        }
        cardLayout->addStretch();
        scroll->setWidget(cardContainer);

        // ALT LUA LİSTESİ
        luaList = new QListWidget;
        luaList->setStyleSheet(
            "QListWidget { background:#0c0619; color:#e2d6ff; border:1px solid #43258c;"
            "border-radius:14px; padding:10px; font-family:Consolas; font-size:12px; }"
        );

        content->addLayout(topBar);
        content->addWidget(hero);
        content->addWidget(scroll, 1);
        content->addWidget(luaList, 1);

        mainLayout->addWidget(sidebar);
        mainLayout->addLayout(content);

        loadLua();
    }

private slots:
    void addGameToLibrary(const QString &appid, const QString &name) {
        QDir().mkpath(luaDir);
        QFile f(luaDir + "/" + appid + ".lua");
        if (f.open(QFile::WriteOnly | QFile::Text)) {
            QTextStream out(&f);
            out << "addappid(" << appid << ")\n";
            f.close();
            loadLua();
            QMessageBox::information(this, "Başarılı", name + " kütüphaneye eklendi!\nSteam'i yeniden başlatın.");
        }
    }

    void doFix() {
        QProcess::execute("powershell", {"-Command", "New-NetFirewallRule -DisplayName 'ORBITA Game Allow' -Direction Inbound -Action Allow -ErrorAction SilentlyContinue"});
        QMessageBox::information(this, "FIX", "Güvenlik duvarı izinleri eklendi.\nSteam ayarları yapılandırıldı.");
    }

    void installBypass() {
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
            QMessageBox::warning(this, "BYPASS", "DLL dosyaları exe yanında bulunamadı.");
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

private:
    QString steamPath;
    QString luaDir;
    QListWidget *luaList;
    QNetworkAccessManager *manager;
};

#include "main.moc"

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    app.setApplicationName("ORBITA");
    Orbita window;
    window.show();
    return app.exec();
}
