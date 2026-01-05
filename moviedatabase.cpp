#include "moviedatabase.h"
#include <QFile>
#include <QTextStream>
#include <QFileInfo>
#include <QDir>

// Normalize strings for better searching (lowercase, remove spaces)
static QString normalize(const QString &s)
{
    QString out = s.toLower();
    out.remove(' ');
    return out;
}

MovieDatabase::MovieDatabase(QObject *parent)
    : QObject(parent)
{
}

void MovieDatabase::rebuildIndices()
{
    m_titleToIndex.clear();
    m_genreIndex.clear();

    for (int i = 0; i < m_movies.size(); ++i) {
        const Movie &m = m_movies[i];
        m_titleToIndex.insert(m.title.toLower(), i);
        m_genreIndex[m.genre].append(i);
    }
}

bool MovieDatabase::loadMovies(const QString &filePath)
{
    m_movies.clear();

    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        return false;
    }

    QTextStream in(&file);

    // Skip header line
    if (!in.atEnd()) {
        in.readLine();
    }

    int idCounter = 0;
    while (!in.atEnd()) {
        const QString line = in.readLine();
        if (line.trimmed().isEmpty())
            continue;

        // CSV format: title;genre;year;rating;description
        QStringList parts = line.split(';');
        if (parts.size() < 5)
            continue;

        Movie m;
        m.id = idCounter++;
        m.title = parts[0].trimmed();
        m.genre = parts[1].trimmed();
        m.year = parts[2].trimmed().toInt();
        m.rating = parts[3].trimmed().toDouble();
        m.description = parts[4].trimmed();

        m_movies.append(m);
    }

    rebuildIndices();
    return true;
}

bool MovieDatabase::loadUsers(const QString &filePath)
{
    m_users.clear();

    QFile file(filePath);
    if (!file.exists()) {
        // No file yet: create a default admin user in memory.
        User u;
        u.username = "admin";
        u.password = "admin";
        m_users.insert(u.username.toLower(), u);
        return true;
    }
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        return false;
    }

    QTextStream in(&file);

    while (!in.atEnd()) {
        const QString line = in.readLine();
        if (line.trimmed().isEmpty())
            continue;

        // Simple format: username;password
        QStringList parts = line.split(';');
        if (parts.size() < 2)
            continue;

        User u;
        u.username = parts[0].trimmed();
        u.password = parts[1].trimmed();

        m_users.insert(u.username.toLower(), u);
    }

    return true;
}

bool MovieDatabase::saveUsers(const QString &filePath) const
{
    QFileInfo info(filePath);
    QDir().mkpath(info.path());  // ensure data directory exists

    QFile file(filePath);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        return false;
    }

    QTextStream out(&file);

    if (m_users.isEmpty()) {
        // Safety: guarantee at least admin/admin exists.
        out << "admin;admin\n";
        return true;
    }

    for (auto it = m_users.constBegin(); it != m_users.constEnd(); ++it) {
        const User &u = it.value();
        out << u.username << ';' << u.password << '\n';
    }

    return true;
}

bool MovieDatabase::hasUser(const QString &username) const
{
    return m_users.contains(username.toLower());
}

bool MovieDatabase::checkCredentials(const QString &username, const QString &password, User &outUser) const
{
    const QString key = username.toLower();
    if (!m_users.contains(key))
        return false;

    const User &stored = m_users.value(key);
    if (stored.password != password)
        return false;

    outUser = stored;
    return true;
}

bool MovieDatabase::createUser(const QString &username, const QString &password, User &outUser)
{
    const QString key = username.toLower();
    if (m_users.contains(key))
        return false;

    User u;
    u.username = username;
    u.password = password;

    m_users.insert(key, u);
    outUser = u;
    return true;
}

bool MovieDatabase::updateUser(const User &user)
{
    const QString key = user.username.toLower();
    if (!m_users.contains(key))
        return false;

    m_users[key] = user;
    return true;
}

QVector<Movie> MovieDatabase::searchByTitle(const QString &text) const
{
    QVector<Movie> result;
    QString q = normalize(text.trimmed());

    if (q.isEmpty())
        return result;

    for (const Movie &m : m_movies) {
        QString titleNorm = normalize(m.title);
        QString genreNorm = normalize(m.genre);
        QString descNorm  = normalize(m.description);
        QString yearStr   = QString::number(m.year);

        bool match =
            titleNorm.contains(q) ||
            genreNorm.contains(q) ||
            descNorm.contains(q) ||
            yearStr.contains(q);

        if (match) {
            result.push_back(m);
        }
    }

    return result;
}


int MovieDatabase::movieIndexByTitle(const QString &title) const
{
    return m_titleToIndex.value(title.toLower(), -1);
}

const Movie *MovieDatabase::movieById(int id) const
{
    for (const Movie &m : m_movies) {
        if (m.id == id) {
            return &m;
        }
    }
    return nullptr;
}
