#include "Squirrel.hpp"

const int Squirrel::MOVES = 2;
const int Squirrel::MOVE_ENERGY = 5;

static const Direction SQUL_DIRS[2] = {UP, LEFT};

Squirrel::Squirrel()
{
  energy = MOVE_ENERGY * 4;
  dir_index = 0;
}

Squirrel::Squirrel(int e)
{
  energy = e;
  dir_index = 0;
}

AgentType Squirrel::get_type() const
{
  return SQUL;
}

int Squirrel::get_energy() const
{
  return energy;
}

void Squirrel::energize(int e)
{
  energy += e;
}

Direction Squirrel::action() const
{
  return SQUL_DIRS[dir_index];
}

// wrap direction again if at end of sequences
Direction Squirrel::next_action()
{
  if (dir_index + 1 >= MOVES) {
    dir_index = 0;
   } else {
    dir_index = dir_index + 1;
   }
   return SQUL_DIRS[dir_index];
}

// energy just has to be above 0
bool Squirrel::can_act() const
{
  return energy > 0;
}

// pay energy and advance direction
// if no energy then do nothing, plus energy clamps at 0
bool Squirrel::act()
{
  if (energy <= 0) {
    return false;
  } else {
    energy -= MOVE_ENERGY;

    if (energy < 0) {
      energy = 0;
    }
  }

  next_action();
  return true;
}