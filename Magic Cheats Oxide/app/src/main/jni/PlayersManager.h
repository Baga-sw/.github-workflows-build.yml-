static vector<void*> players;

bool playerFind(void *player) {
    if (player != NULL) {
        for (int i = 0; i < players.size(); i++) {
            if (player == players[i]) return true;
        }
    }
    return false;
}

void removePlayer(void *player) {
      for (int i = 0; i < players.size(); i++) {
      if (players[i] == player) {
        players.erase(players.begin() + i);
        return;
      }
   }
}

void clearPlayers() {
    vector<void*> pls;
    for (int i = 0; i < players.size(); i++) {
        if (players[i] != NULL) {
            pls.push_back(players[i]);
        }
    }
    players = pls;
}
