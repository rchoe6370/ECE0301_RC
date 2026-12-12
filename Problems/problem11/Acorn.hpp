#ifndef ACORN_HPP
#define ACORN_HPP

#include "Agent.hpp"

class Acorn : public Agent
{
private:
  // private memebers to keep track of current energy and current direciton step

  int dir_index;
  int energy;

public:
  static const int PHOTO_ENERGY;
  static const int GROW_ENERGY;
  static const int MOVES;

  Acorn();
  Acorn(int e);
  AgentType get_type() const;
  int get_energy() const;
  void energize(int e);
  Direction action() const;
  Direction next_action();
  bool can_act() const;
  bool act();
};

#endif