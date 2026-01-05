#include "recommender.h"
#include <queue>
#include <utility>
#include <algorithm>

Recommender::Recommender(MovieDatabase *db, QObject *parent)
    : QObject(parent),
      m_db(db)
{
}

// Combine base rating with user's genre preferences and prior movie rating.
double Recommender::scoreMovieForUser(const Movie &movie, const User &user) const
{
    double score = movie.rating; // 0-10 base rating

    int genrePref = user.genrePreference.value(movie.genre, 0);
    score += 0.7 * genrePref; // weight of genre preference

    if (user.movieRatings.contains(movie.id)) {
        int r = user.movieRatings.value(movie.id);
        score += 3.0 * r; // strong positive or negative
    }

    return score;
}

QVector<ScoredMovie> Recommender::recommendForUser(const User &user, int maxCount) const
{
    QVector<ScoredMovie> results;

    const QVector<Movie> &all = m_db->movies();   // FIXED

    for (const Movie &m : all) {
        double s = scoreMovieForUser(m, user);

        ScoredMovie sm;
        sm.movie = m;
        sm.score = s;

        results.push_back(sm);
    }

    // Sort by score (highest first)
    std::sort(results.begin(), results.end(),
              [](const ScoredMovie &a, const ScoredMovie &b) {
                  return a.score > b.score;
              });

    // Trim list
    if (results.size() > maxCount)
        results.resize(maxCount);

    return results;
}


void Recommender::applyLike(User &user, const Movie &movie)
{
    user.movieRatings[movie.id] = +1;
    int current = user.genrePreference.value(movie.genre, 0);
    user.genrePreference[movie.genre] = current + 1;
}

void Recommender::applyDislike(User &user, const Movie &movie)
{
    user.movieRatings[movie.id] = -1;
    int current = user.genrePreference.value(movie.genre, 0);
    user.genrePreference[movie.genre] = current - 1;
}
