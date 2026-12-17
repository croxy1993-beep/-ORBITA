#include "MainWindow.h"
#include "OnlineFixFetcher.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QScrollArea>
#include <QMessageBox>
#include <QDir>
#include <QFile>
#include <QTextStream>
#include <QSettings>
#include <QFileInfo>
#include <QDateTime>
#include <QProcess>
#include <QStandardPaths>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent) {
    setWindowTitle("ORBITA - Senin Oyun Dünyan");
    resize(1400, 820);
    setMinimumSize(1200, 700);

    QSettings settings("HKEY_CURRENT_USER\\Software\\Valve\\Steam", QSettings::NativeFormat);
    steamPath = settings.value("SteamPath").toString().replace("/", "\\");
    if (steamPath.isEmpty()) steamPath = "C:\\Program Files (x86)\\Steam";
    luaDir = steamPath + "\\config\\lua";

    auto *central = new QWidget(this);
    setCentralWidget(central);

    auto *root = new QHBoxLayout(central);
    root->setContentsMargins(0, 0, 0, 0);
    root->setSpacing(0);

    root->addWidget(buildSidebar());
    auto *content = new QWidget();
    auto *contentLayout = new QHBoxLayout(content);
    contentLayout->setContentsMargins(20, 20, 20, 20);
    contentLayout->setSpacing(20);
    contentLayout->addWidget(buildCenter(), 1);
    contentLayout->addWidget(buildRightPanel());
    root->addWidget(content, 1);

    loadExistingLua();
}

QWidget* MainWindow::buildSidebar() {
    auto *sidebar = new QFrame();
    sidebar->setFixedWidth(220);
    sidebar->setObjectName("sidebar");
    auto *layout = new QVBoxLayout(sidebar);
    layout->setContentsMargins(16, 24, 16, 24);
    layout->setSpacing(8);

    auto *logo = new QLabel("ORBITA");
    logo->setObjectName("logo");
    logo->setAlignment(Qt::AlignCenter);
    layout->addWidget(logo);

    auto *sub = new QLabel("Senin Oyun Dünyan");
    sub->setObjectName("logoSub");
    sub->setAlignment(Qt::AlignCenter);
    layout->addWidget(sub);
    layout->addSpacing(24);

    const QStringList items = {
        "Ana Sayfa", "Ücretsiz Oyunlar", "Otomatik Ekleme",
        "Oyun Kütüphanem", "Favoriler", "Bildirimler", "Ayarlar", "Hakkında"
    };
    for (int i = 0; i < items.size(); ++i) {
        auto *btn = new QPushButton(items[i]);
        btn->setObjectName(i == 0 ? "menuSelected" : "menuItem");
        btn->setCursor(Qt::PointingHandCursor);
        connect(btn, &QPushButton::clicked, this, [this, i]() { onNavigate(i); });
        layout->addWidget(btn);
    }
    layout->addStretch();

    auto *premium = new QFrame();
    premium->setObjectName("premiumBox");
    auto *pl = new QVBoxLayout(premium);
    pl->addWidget(new QLabel("Premium Özellikler"));
    auto *premiumDesc = new QLabel("Daha fazla avantaj için\nPremium'a yükselt!");
    premiumDesc->setWordWrap(true);
    pl->addWidget(premiumDesc);
    layout->addWidget(premium);

    return sidebar;
}

QWidget* MainWindow::buildCenter() {
    auto *center = new QWidget();
    auto *layout = new QVBoxLayout(center);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(16);

    searchEdit = new QLineEdit();
    searchEdit->setPlaceholderText("Oyun adı veya AppID ara...");
    searchEdit->setObjectName("searchEdit");
    layout->addWidget(searchEdit);

    auto *addBox = new QFrame();
    addBox->setObjectName("statusBox");
    auto *addLayout = new QHBoxLayout(addBox);

    appIdEdit = new QLineEdit();
    appIdEdit->setPlaceholderText("AppID (örn: 1361510)");
    depotEdit = new QLineEdit();
    depotEdit->setPlaceholderText("Depot Key (opsiyonel)");
    tokenEdit = new QLineEdit();
    tokenEdit->setPlaceholderText("Token (opsiyonel)");

    auto *addBtn = new QPushButton("Lua'ya Ekle");
    connect(addBtn, &QPushButton::clicked, this, &MainWindow::onAddAppId);

    auto *fetchBtn = new QPushButton("Online Fix İndir");
    connect(fetchBtn, &QPushButton::clicked, this, &MainWindow::onFetchOnlineFix);

    addLayout->addWidget(appIdEdit);
    addLayout->addWidget(depotEdit);
    addLayout->addWidget(tokenEdit);
    addLayout->addWidget(addBtn);
    addLayout->addWidget(fetchBtn);
    layout->addWidget(addBox);

    auto *hero = new QFrame();
    hero->setObjectName("heroBanner");
    hero->setMinimumHeight(180);
    auto *heroLayout = new QVBoxLayout(hero);
    auto *heroTitle = new QLabel("ORBITA");
    heroTitle->setObjectName("heroTitle");
    auto *heroSub = new QLabel("SENİN OYUN DÜNYAN");
    heroSub->setObjectName("heroSub");
    auto *heroDesc = new QLabel("Steam'deki oyunları yönet, online fix indir ve kütüphanene ekle!");
    heroDesc->setWordWrap(true);
    heroLayout->addWidget(heroTitle);
    heroLayout->addWidget(heroSub);
    heroLayout->addWidget(heroDesc);
    heroLayout->addStretch();
    layout->addWidget(hero);

    progressBar = new QProgressBar();
    progressBar->setVisible(false);
    layout->addWidget(progressBar);

    auto *sectionTitle = new QLabel("Mevcut Lua Yapılandırması");
    sectionTitle->setObjectName("sectionTitle");
    layout->addWidget(sectionTitle);

    auto *scroll = new QScrollArea();
    scroll->setWidgetResizable(true);
    scroll->setObjectName("cardScroll");
    activityList = new QListWidget();
    scroll->setWidget(activityList);
    layout->addWidget(scroll, 1);

    return center;
}

QWidget* MainWindow::buildRightPanel() {
    auto *panel = new QFrame();
    panel->setFixedWidth(280);
    panel->setObjectName("rightPanel");
    auto *layout = new QVBoxLayout(panel);
    layout->setContentsMargins(16, 16, 16, 16);
    layout->setSpacing(16);

    auto *statusBox = new QFrame();
    statusBox->setObjectName("statusBox");
    auto *sl = new QHBoxLayout(statusBox);
    auto *dot = new QLabel("●");
    dot->setStyleSheet("color:#22c55e; font-size:18px;");
    auto *statusText = new QVBoxLayout();
    statusText->addWidget(new QLabel("Uygulama Aktif"));
    auto *statusDesc = new QLabel("Otomatik ekleme açık");
    statusDesc->setObjectName("statusDesc");
    statusText->addWidget(statusDesc);
    activeToggle = new QPushButton("Açık");
    activeToggle->setCheckable(true);
    activeToggle->setChecked(true);
    activeToggle->setObjectName("toggleBtn");
    connect(activeToggle, &QPushButton::toggled, this, &MainWindow::onToggleActive);
    sl->addWidget(dot);
    sl->addLayout(statusText);
    sl->addStretch();
    sl->addWidget(activeToggle);
    layout->addWidget(statusBox);

    auto *actTitle = new QLabel("Son Etkinlikler");
    actTitle->setObjectName("sectionTitleSmall");
    layout->addWidget(actTitle);

    auto *logList = new QListWidget();
    logList->setObjectName("activityList");
    layout->addWidget(logList, 1);

    return panel;
}

void MainWindow::loadExistingLua() {
    activityList->clear();
    QDir dir(luaDir);
    if (!dir.exists()) {
        activityList->addItem("# Lua dizini yok: " + luaDir);
        return;
    }
    for (const auto &info : dir.entryInfoList({"*.lua"}, QDir::Files)) {
        QFile f(info.absoluteFilePath());
        if (f.open(QFile::ReadOnly)) {
            activityList->addItem("── " + info.fileName() + " ──");
            for (const QString &line : QString::fromUtf8(f.readAll()).split('\n')) {
                if (!line.trimmed().isEmpty())
                    activityList->addItem(line);
            }
        }
    }
}

void MainWindow::onAddAppId() {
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
    }
    appIdEdit->clear();
    depotEdit->clear();
    tokenEdit->clear();
    loadExistingLua();
}

void MainWindow::onFetchOnlineFix() {
    QString gameName = appIdEdit->text().trimmed();
    if (gameName.isEmpty()) {
        QMessageBox::warning(this, "Uyarı", "Oyun adı veya AppID girin");
        return;
    }
    progressBar->setVisible(true);
    progressBar->setRange(0, 0);
    OnlineFixFetcher fetcher;
    QString url = fetcher.searchGame(gameName);
    if (url.isEmpty()) {
        progressBar->setVisible(false);
        QMessageBox::warning(this, "Bulunamadı", "online-fix.me'de oyun bulunamadı");
        return;
    }
    QString archive = fetcher.downloadAndExtract(url, "online-fix.me", luaDir);
    progressBar->setVisible(false);
    QMessageBox::information(this, "Tamamlandı", "İndirilen dosya: " + archive);
    loadExistingLua();
}

void MainWindow::onToggleActive(bool checked) {
    activeToggle->setText(checked ? "Açık" : "Kapalı");
}

void MainWindow::onNavigate(int index) {
    Q_UNUSED(index);
}
