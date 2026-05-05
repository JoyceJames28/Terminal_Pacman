#pragma once

/**
 * @file scoreboard.h
 * @brief Persistent high-score tracking backed by `scoreboard.txt`.
 *
 * The game maintains a simple text file where each line is:
 *
 *   NAME SCORE
 *
 * On startup, the file is read into memory. On shutdown, it is rewritten with the
 * (potentially updated) scores.
 */

#include <string>
#include <vector>

namespace terminal_pacman {

class Scoreboard {
public:
  Scoreboard();
  ~Scoreboard();

  void display_top_5() const;
  void ensure_player_exists(const std::string& player_name);
  void update_player_score(const std::string& player_name, int new_score);

private:
  struct Player {
    std::string name;
    int score = 0;
  };

  int find_player_index(const std::string& player_name) const;

  const std::string file_path_ = "scoreboard.txt";
  std::vector<Player> players_;
};

} // namespace terminal_pacman

