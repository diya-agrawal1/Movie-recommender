# Movie-recommender
A c++ based movie recommendation system using Qt GUI
✨ Features

👤 User System
Login with username + password
Sign-up for new users
Default admin account auto-created if no users exist:
username: admin
password: admin

🎬 Main Application
Personalized movie recommendations
Like / Dislike movies
Reset preferences anytime
Search movies by title substring
View full movie details:
title
genre
year
rating
description

🧠 Recommendation Logic
Custom score per user per movie:
Score = rating + 0.7 × genrePreference + 3 × explicitMovieRating
Where:
explicitMovieRating = +1 (like) or −1 (dislike)
Results selected using max-heap (priority_queue)

🧩 Data Structures Used
Concept	                Implementation	    Purpose
Hash Table	            QHash	              user database, movie lookup
Dynamic Array	          QVector	            movie lists & results
Heap / Priority Queue	  std::priority_queue	top-K recommendations
File I/O	              text & CSV files	  persistent storage

📁 Project Structure
MovieRecommenderQt/
├── main.cpp
├── mainwindow.*          # main UI
├── loginwindow.*         # login page
├── signupdialog.*        # user creation dialog
├── movie.*               # movie entity
├── moviedatabase.*       # loads & stores movies
├── recommender.*         # scoring and recommendation
├── user.h                # user model
├── data/
│   ├── movies.csv        # movie catalogue
│   └── users.txt         # user credentials (auto-generated)
└── MovieRecommenderQt.pro

🛠️ Requirements
Qt 6.x (tested on 6.9.3)
Qt Creator
C++17 compatible compiler
MinGW 64-bit (recommended)

▶️ How to Build & Run (Qt Creator + qmake)
Extract the project zip
Open Qt Creator
File → Open Project…
Select: MovieRecommenderQt.pro
Configure with: Desktop Qt 6.x MinGW 64-bit
Build (Ctrl + B)
Ensure data/ folder is visible to the executable:
The app automatically searches:
    <build>/data/movies.csv
    <build>/../data/movies.csv
    <build>/../../data/movies.csv

🎯 Learning Outcomes
You can explain this project for:
hashing & collisions
vector vs list
priority queue / heap
object-oriented design
file persistence
GUI programming in Qt6

📌 Future Enhancements (optional ideas)
content-based filtering
collaborative filtering
poster images
export recommendations
PySide/PyQt port
dark mode UI
