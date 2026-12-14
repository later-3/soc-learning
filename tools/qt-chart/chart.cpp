// chart.cpp v2 — 双面板：左=bank eff 分组柱状图；右=总线延迟柱状图
#include <QApplication>
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>
#include <QFile>
#include <QImage>
#include <QPainter>
#include <QFont>
#include <QDebug>
#include <vector>
#include <map>
#include <algorithm>

struct Rec { int banks, chunk; QString pattern; double eff; };

int main(int argc, char** argv) {
    QApplication app(argc, argv);
    QString sweepPath = argc > 1 ? argv[1] : QStringLiteral("sweep.json");
    QString latPath   = argc > 2 ? argv[2] : QStringLiteral("lat.json");
    QString out       = argc > 3 ? argv[3] : QStringLiteral("chart.png");

    // ---- 读 sweep ----
    QFile f(sweepPath);
    if (!f.open(QIODevice::ReadOnly)) { qCritical("open %s failed", qPrintable(sweepPath)); return 2; }
    auto doc = QJsonDocument::fromJson(f.readAll());
    if (!doc.isArray()) { qCritical("sweep json is not array"); return 3; }
    std::vector<Rec> recs;
    for (auto v : doc.array()) {
        auto o = v.toObject();
        recs.push_back({o["banks"].toInt(), o["chunk"].toInt(), o["pattern"].toString(), o["eff"].toDouble()});
    }

    // ---- 读 latency ----
    double latW = -1, latR = -1; QString latSrc;
    QFile fl(latPath);
    if (fl.open(QIODevice::ReadOnly)) {
        auto lo = QJsonDocument::fromJson(fl.readAll()).object();
        latW = lo["write_cycles"].toDouble(-1);
        latR = lo["read_cycles"].toDouble(-1);
        latSrc = lo["src"].toString();
    }

    std::vector<QString> groups;
    std::map<QString, std::map<QString, double>> effBy;
    for (auto& r : recs) {
        QString g = QString("%1x%2").arg(r.banks).arg(r.chunk);
        if (std::find(groups.begin(), groups.end(), g) == groups.end()) groups.push_back(g);
        effBy[g][r.pattern] = r.eff;
    }
    const QStringList pats = {"seq", "same_bank", "random"};
    const QColor colors[] = {QColor(64,132,214), QColor(214,96,64), QColor(96,170,96)};

    const int Wd = 1440, Ht = 620;
    QImage img(Wd, Ht, QImage::Format_ARGB32);
    img.fill(QColor(250,250,252));
    QPainter p(&img);
    p.setRenderHint(QPainter::Antialiasing, true);

    p.setFont(QFont("DejaVu Sans", 14, QFont::Bold));
    p.setPen(Qt::black);
    p.drawText(QRect(0, 10, Wd, 28), Qt::AlignCenter,
               QStringLiteral("SRAM 存储子系统：bank/交错 有效带宽  +  总线延迟（Verilator 实测）"));

    // ===== 左面板：eff =====
    int L = 70, T = 70, panelH = 430, leftW = 860;
    double plotH = panelH;
    p.setFont(QFont("DejaVu Sans", 9));
    for (int i = 0; i <= 5; i++) {
        double v = i / 5.0;
        int y = T + int(plotH * (1.0 - v));
        p.setPen(QPen(QColor(222,222,228), 1));
        p.drawLine(L, y, L + leftW, y);
        p.setPen(Qt::darkGray);
        p.drawText(QRect(10, y - 8, L - 16, 16), Qt::AlignRight | Qt::AlignVCenter, QString::number(v, 'f', 1));
    }
    p.setPen(Qt::black);
    p.drawLine(L, T, L, int(T + plotH));
    p.drawLine(L, int(T + plotH), L + leftW, int(T + plotH));
    p.setFont(QFont("DejaVu Sans", 11, QFont::Bold));
    p.drawText(QRect(L, T - 26, leftW, 20), Qt::AlignLeft, QStringLiteral("eff = grants / (cycles × 端口数)"));

    int ng = int(groups.size());
    double gw = double(leftW) / std::max(1, ng);
    for (int gi = 0; gi < ng; gi++) {
        const QString& g = groups[gi];
        double gx = L + gi * gw;
        for (int pi = 0; pi < pats.size(); pi++) {
            auto it = effBy[g].find(pats[pi]);
            if (it == effBy[g].end()) continue;
            double v = it->second;
            double bw = gw / 3.6, bx = gx + gw * (0.12 + 0.28 * pi);
            double bh = plotH * std::min(1.0, std::max(0.0, v));
            p.setPen(Qt::NoPen); p.setBrush(colors[pi]);
            p.drawRect(QRectF(bx, T + plotH - bh, bw, bh));
            p.setPen(Qt::black);
            p.drawText(QRectF(bx - 6, T + plotH - bh - 16, bw + 12, 14), Qt::AlignCenter, QString::number(v, 'f', 2));
        }
        p.setPen(Qt::black);
        p.drawText(QRectF(gx, T + plotH + 6, gw, 16), Qt::AlignCenter, QString("%1").arg(g));
    }
    p.setFont(QFont("DejaVu Sans", 9));
    p.drawText(QRectF(L, T + plotH + 26, leftW, 16), Qt::AlignCenter, QStringLiteral("banks × chunk"));

    // ===== 右面板：latency =====
    int R0 = 1000, rw = 380;
    p.setPen(Qt::black);
    p.drawLine(R0, T, R0, int(T + plotH));
    p.drawLine(R0, int(T + plotH), R0 + rw, int(T + plotH));
    p.setFont(QFont("DejaVu Sans", 11, QFont::Bold));
    p.drawText(QRect(R0, T - 26, rw, 20), Qt::AlignLeft, QStringLiteral("总线延迟（cycle）"));
    double vmax = std::max(8.0, std::max(latW, latR) * 1.3);
    for (int i = 0; i <= 4; i++) {
        double v = vmax * i / 4.0;
        int y = T + int(plotH * (1.0 - v / vmax));
        p.setPen(QPen(QColor(222,222,228), 1));
        p.drawLine(R0, y, R0 + rw, y);
        p.setPen(Qt::darkGray);
        p.setFont(QFont("DejaVu Sans", 8));
        p.drawText(QRect(R0 - 46, y - 7, 40, 14), Qt::AlignRight | Qt::AlignVCenter, QString::number(v, 'f', 0));
    }
    struct Bar { QString name; double v; QColor c; };
    std::vector<Bar> lats;
    if (latW >= 0) lats.push_back({QStringLiteral("write"), latW, QColor(64,132,214)});
    if (latR >= 0) lats.push_back({QStringLiteral("read"),  latR, QColor(214,96,64)});
    double bw2 = rw / 4.0;
    for (size_t i = 0; i < lats.size(); i++) {
        double bh = plotH * std::min(1.0, lats[i].v / vmax);
        double bx = R0 + 40 + i * bw2 * 1.4;
        p.setPen(Qt::NoPen); p.setBrush(lats[i].c);
        p.drawRect(QRectF(bx, T + plotH - bh, bw2, bh));
        p.setPen(Qt::black);
        p.setFont(QFont("DejaVu Sans", 10));
        p.drawText(QRectF(bx - 10, T + plotH - bh - 18, bw2 + 20, 16), Qt::AlignCenter,
                   QString::number(lats[i].v, 'f', 1));
        p.setFont(QFont("DejaVu Sans", 9));
        p.drawText(QRectF(bx - 10, T + plotH + 6, bw2 + 20, 16), Qt::AlignCenter, lats[i].name);
    }

    // 图例 + 来源
    int lx = L, ly = int(T + plotH) + 60;
    p.setFont(QFont("DejaVu Sans", 9));
    for (int pi = 0; pi < pats.size(); pi++) {
        p.setPen(Qt::NoPen); p.setBrush(colors[pi]);
        p.drawRect(QRect(lx, ly, 12, 12));
        p.setPen(Qt::black);
        p.drawText(QRect(lx + 18, ly - 1, 110, 14), Qt::AlignLeft | Qt::AlignVCenter, pats[pi]);
        lx += 130;
    }
    p.drawText(QRect(L, ly + 22, Wd - L - 40, 16), Qt::AlignLeft,
               QStringLiteral("数据源: sweep.json（15 组配置）+ lat.json（%1）").arg(latSrc));
    p.end();

    if (!img.save(out)) { qCritical("save failed"); return 4; }
    printf("OK saved %s (%dx%d) records=%d groups=%d latW=%.1f latR=%.1f\n",
           qPrintable(out), Wd, Ht, int(recs.size()), ng, latW, latR);
    return 0;
}
