#include "scoreboard.h"

#include <algorithm>
#include <fstream>
#include <iostream>

namespace terminal_pacman {

Scoreboard::Scoreboard() {
  std::ifstream in(file_path_);
  if (!in.is_open()) {
    std::cout << "Warning: could not open `" << file_path_ << "`. A new one will be created.\n";
    return;
  }

  Player p;
  while (in >> p.name >> p.score) {
    players_.push_back(p);
  }
}

Scoreboard::~Scoreboard() {
  std::ofstream out(file_path_);
  if (!out.is_open()) {
    std::cout << "Error: could not write `" << file_path_ << "`.\n";
    return;
  }

  for (const auto& p : players_) {
    out << p.name << " " << p.score << "\n";
  }
}

int Scoreboard::find_player_index(const std::string& player_name) const {
  for (int i = 0; i < static_cast<int>(players_.size()); i++) {
    if (players_[i].name == player_name) {
      return i;
    }
  }
  return -1;
}

void Scoreboard::display_top_5() const {
  std::vector<Player> sorted = players_;
  std::sort(sorted.begin(), sorted.end(), [](const Player& a, const Player& b) {
    return a.score > b.score;
  });

  std::cout << "TOP 5 HIGH SCORES:\n";
  std::cout << "RANK\tPLAYER NAME\tHIGHSCORE\n";
  const int count = std::min<int>(static_cast<int>(sorted.size()), 5);
  for (int i = 0; i < count; i++) {
    std::cout << (i + 1) << "\t" << sorted[i].name << "\t\t" << sorted[i].score << "\n";
  }
  std::cout << "\n";
}

void Scoreboard::ensure_player_exists(const std::string& player_name) {
  const int idx = find_player_index(player_name);
  if (idx >= 0) {
    std::cout << "Welcome back " << player_name << ", your high score is " << players_[idx].score << ".\n\n";
    return;
  }

  Player p;
  p.name = player_name;
  p.score = 0;
  players_.push_back(p);
  std::cout << "Welcome " << player_name << ", you have no previous high score.\n\n";
}

void Scoreboard::update_player_score(const std::string& player_name, int new_score) {
  const int idx = find_player_index(player_name);
  if (idx < 0) {
    // Defensive: should not happen if `ensure_player_exists` was called.
    Player p;
    p.name = player_name;
    p.score = new_score;
    players_.push_back(p);
    return;
  }

  if (new_score > players_[idx].score) {
    players_[idx].score = new_score;
    std::cout << "Congratulations " << player_name << ", you set a new high score of " << new_score << "!\n\n";
  } else {
    std::cout << "Nice job " << player_name << ", but you didn't beat your high score of " << players_[idx].score << ".\n\n";
  }
}

} // namespace terminal_pacman

