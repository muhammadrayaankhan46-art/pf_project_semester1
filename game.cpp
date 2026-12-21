// -------------------- Top five scores --------------------

void loadScores() {
    ifstream file("highscores.txt");
    records = 0;
    // One line per player, for example "90 Ali Khan".
    while (records < 5 && file >> points[records]) {
        file.get();                       // Skip the space after the score.
        getline(file, names[records]);
        records++;
    }
}

void saveScore() {
    int i = 0;
    while (i < records && points[i] >= score)
        i++;
    if (i == 5) return;

    // Move the lower scores down one place to make room.
    if (records < 5) records++;
    for (int j = records - 1; j > i; j--) {
        points[j] = points[j - 1];
        names[j] = names[j - 1];
    }
    points[i] = score;
    names[i] = player;

    ofstream file("highscores.txt");
    for (int j = 0; j < records; j++)
        file << points[j] << " " << names[j] << "\n";
    if (!file) cout << "Could not save highscores.txt\n";
}

// -------------------- Roads and positions --------------------

// Directions in clockwise order: 0 right, 1 down, 2 left, 3 up.
// Return -1 if the move would go outside the board.
int neighbour(int p, int d) {
    if (d == 0 && p % N < N - 1) return p + 1;
    if (d == 1 && p / N < N - 1) return p + N;
    if (d == 2 && p % N > 0)     return p - 1;
    if (d == 3 && p / N > 0)     return p - N;
    return -1;
}

int carAt(int p) {
    for (int i = 0; i < carCount; i++)
        if (car[i] == p) return i;
    return -1;
}

int emptyRoad() {
    int p;
    do {
        p = rand() % CELLS;
    } while (board[p] != ROAD || p == taxi || p == destination || carAt(p) != -1);
    return p;
}

// Visit the closest roads first. Each road is added to order[] just once.
// previousCell remembers how we got there. This also helps AUTO find a route.
int findRoads(bool avoidCars) {
    for (int i = 0; i < CELLS; i++)
        previousCell[i] = -1;
    order[0] = taxi;
    previousCell[taxi] = taxi;
    int count = 1;

    for (int i = 0; i < count; i++) {
        int p = order[i];
        for (int d = 0; d < 4; d++) {
            int q = neighbour(p, d);
            if (q < 0 || board[q] != ROAD || previousCell[q] != -1) continue;
            if (avoidCars && carAt(q) != -1) continue;
            previousCell[q] = p;
            order[count] = q;
            count++;
        }
    }
    return count;
}
