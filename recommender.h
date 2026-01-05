#ifndef RECOMMENDER_H
#define RECOMMENDER_H

#include <QObject>
#include <QVector>
#include "movie.h"
#include "user.h"
#include "moviedatabase.h"

// Recommendation engine using a max-heap (priority_queue).
struct ScoredMovie {
    Movie movie;
    double score;
};
class Recommender : public QObject
{
    Q_OBJECT
public:
    explicit Recommender(MovieDatabase *db, QObject *parent = nullptr);

    QVector<ScoredMovie> recommendForUser(const User &user, int maxCount = 20) const;
    void applyLike(User &user, const Movie &movie);
    void applyDislike(User &user, const Movie &movie);

private:
    MovieDatabase *m_db;

    double scoreMovieForUser(const Movie &movie, const User &user) const;
};

#endif // RECOMMENDER_H
