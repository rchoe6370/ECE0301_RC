#include "Fox.hpp"

const int Fox::MOVES = 4;
const int Fox::MOVE_ENERGY = 7;

static const Direction FOX_DIRS[4] = {UP, UP, UP, LEFT};

Fox::Fox()
{
  energy = 7 * MOVE_ENERGY;
  dir_index = 0;
}

Fox::Fox(int e)
{
  energy = e;
  dir_index = 0;
}

AgentType Fox::get_type() const
{
  return FOX;
}

int Fox::get_energy() const
{
  return energy;
}

void Fox::energize(int e)
{
  energy += e;
}

Direction Fox::action() const
{
  return FOX_DIRS[dir_index];
}


Direction Fox::next_action()
{
  if (dir_index + 1 >= MOVES) {
    dir_index = 0;
   } else {
    dir_index = dir_index + 1;
   }
   return FOX_DIRS[dir_index];
}

bool Fox::can_act() const
{
  return energy > 0;
}

// paying energy and moving
bool Fox::act()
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