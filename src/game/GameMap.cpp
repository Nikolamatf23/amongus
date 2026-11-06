#include "game/GameMap.h"

#include <algorithm>
#include <cmath>
#include <utility>

namespace
{
constexpr double PlacementRadius = 20.0;
constexpr int PlacementStep = 40;
constexpr int MaxSpawnPoints = 10;
constexpr int MaxTaskStations = 12;
}

bool GameMap::load(const QString& backgroundPath, const QString& maskPath)
{
    GameMap loaded;
    const QImage mask(maskPath);
    if (!loaded.m_background.load(backgroundPath) || mask.isNull() ||
        loaded.m_background.size() != mask.size()) {
        return false;
    }

    loaded.m_mask = mask.convertToFormat(QImage::Format_Grayscale8);
    if (loaded.m_mask.isNull()) {
        return false;
    }

    // Privremeni raspored dok ne dobijemo koordinate za konkretnu mapu.
    QVector<QPointF> candidates;
    for (int y = PlacementStep / 2; y < mask.height(); y += PlacementStep) {
        for (int x = PlacementStep / 2; x < mask.width(); x += PlacementStep) {
            const QPointF position(x, y);
            if (loaded.isWalkable(position, PlacementRadius)) {
                candidates.append(position);
            }
        }
    }

    const auto stationCount = std::min<qsizetype>(MaxTaskStations, candidates.size());
    for (qsizetype i = 0; i < stationCount; ++i) {
        loaded.m_stations.append(candidates.at(i * candidates.size() / stationCount));
    }

    const QPointF center(mask.width() / 2.0, mask.height() / 2.0);
    std::stable_sort(candidates.begin(), candidates.end(),
                     [center](const QPointF& a, const QPointF& b) {
        const QPointF first = a - center;
        const QPointF second = b - center;
        return QPointF::dotProduct(first, first) < QPointF::dotProduct(second, second);
    });

    const auto spawnCount = std::min<qsizetype>(MaxSpawnPoints, candidates.size());
    loaded.m_spawnPoints = candidates.mid(0, spawnCount);

    *this = std::move(loaded);
    return true;
}

bool GameMap::isWalkable(const QPointF& pos, double radius) const
{
    if (m_mask.isNull() || !std::isfinite(pos.x()) || !std::isfinite(pos.y()) ||
        !std::isfinite(radius) || radius < 0.0) {
        return false;
    }

    const double left = pos.x() - radius;
    const double right = pos.x() + radius;
    const double top = pos.y() - radius;
    const double bottom = pos.y() + radius;
    if (left < 0.0 || top < 0.0 || right > m_mask.width() || bottom > m_mask.height() ||
        pos.x() >= m_mask.width() || pos.y() >= m_mask.height()) {
        return false;
    }

    if (m_mask.constScanLine(static_cast<int>(pos.y()))[static_cast<int>(pos.x())] <= 127) {
        return false;
    }
    if (radius == 0.0) {
        return true;
    }

    const double radiusSquared = radius * radius;
    for (int y = static_cast<int>(top); y < bottom; ++y) {
        const auto* row = m_mask.constScanLine(y);
        const double dy = pos.y() - std::clamp(pos.y(), double(y), y + 1.0);
        for (int x = static_cast<int>(left); x < right; ++x) {
            if (row[x] > 127) {
                continue;
            }

            // Najbliža tačka na pikselu zida otkriva da li ga krug preseca.
            const double dx = pos.x() - std::clamp(pos.x(), double(x), x + 1.0);
            if (dx * dx + dy * dy < radiusSquared) {
                return false;
            }
        }
    }
    return true;
}

QPixmap GameMap::background() const
{
    return m_background;
}

QSize GameMap::size() const
{
    return m_background.size();
}

QVector<QPointF> GameMap::spawnPoints() const
{
    return m_spawnPoints;
}

QVector<QPointF> GameMap::taskStations() const
{
    return m_stations;
}
