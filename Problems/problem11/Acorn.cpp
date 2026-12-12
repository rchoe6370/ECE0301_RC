#include "Acorn.hpp"

const int Acorn::PHOTO_ENERGY = 5;
const int Acorn::GROW_ENERGY = 20;
const int Acorn::MOVES = 4;

static const Direction ACORN_DIRS[4] = {LEFT, UP, RIGHT, DOWN};

Acorn::Acorn()
{
    energy = PHOTO_ENERGY;
    dir_index = 0;
}

Acorn::Acorn(int e)
{
    energy = e;
    dir_index = 0;
}

AgentType Acorn::get_type() const
{
    return ACORN;
}

int Acorn::get_energy() const
{
    return energy;
}

void Acorn::energize(int e)
{
    energy += PHOTO_ENERGY + e;
}

Direction Acorn::action() const
{
    return ACORN_DIRS[dir_index];
}

Direction Acorn::next_action()
{
    // if at end nof direction array, wrap back to beginning
    // else just move forward one step
   if (dir_index + 1 >= MOVES) {
    dir_index = 0;
   } else {
    dir_index = dir_index + 1;
   }
   return ACORN_DIRS[dir_index];
}

bool Acorn::can_act() const
{
    return energy >= GROW_ENERGY;
}

// uses up GROW_ENERGY and advances direction
bool Acorn::act()
{
    if (energy >= GROW_ENERGY) {
        energy -= GROW_ENERGY;
        next_action();
        return true;
    }
    return false;
}