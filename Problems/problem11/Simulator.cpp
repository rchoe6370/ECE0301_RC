#include "Simulator.hpp"

#include "visualizer/bitmap.hpp"
#include "visualizer/GifFile.hpp"

#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <ostream>
#include <string>
#include <vector>

// Private helper methods.
Location Simulator::loc_from_direction(Location loc, Direction dir)
{
  Location newloc = loc;
  switch (dir)
  {
  case LEFT:
    newloc.col--;
    break;
  case UP:
    newloc.row--;
    break;
  case RIGHT:
    newloc.col++;
    break;
  case DOWN:
    newloc.row++;
  }
  return newloc;
}

//grow if enough energy other photosynthesize
void Simulator::update_acorn(Location loc)
{
  Agent *acorn = simgrid.get_cell(loc);
  int n = size();
  
  //if it cant grow, it just photosynthesizes
  if (!acorn->can_act()) {
    acorn->energize(0);
    return;
  }

  for (int i = 0; i < Acorn::MOVES; i++) {
    Location target = loc_from_direction(loc, acorn->action());
    bool inside = target.row >= 0 && target.row < n && target.col >= 0 && target.col < n;
    //can only move into empty cell
    if (inside && get_type(target) == NONE) {
      acorn->act();
      set(target, ACORN);
      return;
    }
    //stuck but keep energy
    acorn->next_action();
  }
}

void Simulator::update_squirrel(Location loc)
{
  Agent *squl = simgrid.get_cell(loc);
  int n = size();
  
  if (!squl->can_act()) {
    remove(loc);
    return;
  }

  for (int i = 0; i < Squirrel::MOVES; i++) {
    Location target = loc_from_direction(loc, squl->action());
    bool inside = target.row >= 0 && target.row < n && target.col >= 0 && target.col < n;
    
    if (inside) {
      AgentType type = get_type(target);

      //only empty cell or acorn
      if (type == NONE || type == ACORN) {
        if (type == ACORN) {
          //take energy of acorn and remove it
          squl->energize(simgrid.get_cell(target)->get_energy());
          remove(target);
        }

        simgrid.move(loc, target);
        squl->act();
        return;
      }
    }
    //blocked so try next direction
    squl->next_action();
  }
  //pay energy if stuck
  squl->act();
}


void Simulator::update_fox(Location loc)
{
  Agent *fox = simgrid.get_cell(loc);
  int n = size();
  
  // fox with zero energy is dead
  if (!fox->can_act()) {
    remove(loc);
    return;
  }

  for (int i = 0; i < Fox::MOVES; i++) {
    Location target = loc_from_direction(loc, fox->action());
    bool inside = target.row >= 0 && target.row < n && target.col >= 0 && target.col < n;
    
    if (inside) {
      AgentType type = get_type(target);
      
      //can only move to empty cell or squirrel cell
      if (type == NONE || type == SQUL) {
        if (type == SQUL) {
          // takes squirrels energy and also removes the squirrel
          fox->energize(simgrid.get_cell(target)->get_energy());
          remove(target);
        }

        //moving and updating energy
        simgrid.move(loc, target);
        fox->act();
        return;
      }
    }
    //if blcoked
    fox->next_action();
  }
  // all direcitons are blocked, pay energy
  fox->act();
}

// Public methods.
Simulator::Simulator()
{
}

Simulator::Simulator(int start_size)
{
  simgrid.resize(start_size); // Grid::resize throws std::invalid_argument for an invalid size.
}

int Simulator::size() const
{
  return simgrid.get_size();
}

//return type of agent at loc
AgentType Simulator::get_type(Location loc) const
{
  Agent *agent = simgrid.get_cell(loc);
  if (agent == nullptr) {
    return NONE;
  }
  return agent->get_type();
}

//creating new agent at the given loc
bool Simulator::set(Location loc, AgentType atype)
{
  if (atype == NONE || simgrid.get_cell(loc) != nullptr) {
    return false;
  }

  Agent *agent = nullptr;
  if (atype == ACORN) {
    agent = new Acorn();
  } else if (atype == SQUL) {
    agent = new Squirrel();
  } else if (atype = FOX) {
    agent = new Fox();
  } else {
    return false;
  }

  simgrid.set_cell(loc, agent);
  return true;
  
}

//done means grid is empty or only acorns remain
bool Simulator::done() const
{
  int n = size();
  for (int i = 0; i < n; i++) {
    for (int j = 0; j < n; j++) {
      AgentType type = get_type(Location{i, j});
      if (type != NONE && type != ACORN) {
        return false;
      }
    }
  }
  return true;
}

// deletes the agent at loc
bool Simulator::remove(Location loc)
{
  if (get_type(loc) == NONE)
  {
    return false;
  }
  simgrid.set_cell(loc, nullptr);
  return true;
}

void Simulator::clear()
{
  simgrid.clear();
}

//add energy to the agent at loc
bool Simulator::energize(Location loc, int energy)
{
  if (simgrid.get_cell(loc) == nullptr)
  {
    return false;
  }
  simgrid.get_cell(loc)->energize(energy);
  return true;
}

// visit every cell and update whatever agent is there
void Simulator::update()
{
  int size = simgrid.get_size();
  for (int r = 0; r < size; r++)
  {
    for (int c = 0; c < size; c++)
    {
      Location loc{r, c};
      AgentType type = get_type(loc);
      switch (type)
      {
      case ACORN:
        update_acorn(loc);
        break;
      case SQUL:
        update_squirrel(loc);
        break;
      case FOX:
        update_fox(loc);
        break;
      case NONE:
        break;
      }
    }
  }
}

bool Simulator::export_image(std::string outfile)
{
  int size = simgrid.get_size();
  // the vector owns the pixels and frees them on every path out of this function
  std::vector<RGBPIXEL> pixels(std::size_t(size) * size);

  for (int r = 0; r < size; r++)
  {
    for (int c = 0; c < size; c++)
    {
      RGBPIXEL color = ((r + c) % 2 == 0) ? WHITE : BLACK;
      switch (get_type(Location{r, c}))
      {
      case ACORN:
        color = GOLD;
        break;
      case SQUL:
        color = BLUE;
        break;
      case FOX:
        color = GRAY;
        break;
      case NONE:
        break;
      }
      pixels.at(std::size_t(r) * size + c) = color;
    }
  }

  return export_bmp(RGBIMAGEDATA{pixels.data(), size, size}, outfile);
}

/*
Animation export (provided, no changes needed).

  si.export_animation("my_run", 10);      // writes my_run.gif next to your test executable (build folder)
  si.export_animation("my_run", 10, 25);  // same, but 4 frames per second

The GIF shows tick 0 (the grid as it is now) and then one frame after each update, so steps + 1 frames.
The tick number is in the top-left corner and every agent shows its current energy:
  gold circle = Acorn, blue square = Squirrel, red triangle = Fox
Advances the simulation by steps ticks. To animate and keep testing from the same starting point,
build a second Simulator the same way.
*/
bool Simulator::export_animation(std::string outfile, int steps, int delay)
{
  int size = simgrid.get_size();
  if (outfile.empty() || steps < 0 || delay < 1 || delay > MAX_GIF_DELAY || size > MAX_GIF_GRID)
  {
    return false;
  }
  // pixels per cell and size of the energy digits; grids above 16x16 show no numbers
  int cell = (size <= 10) ? 56 : (size <= 16) ? 40
                                              : 20;
  int digit = (size <= 10) ? 3 : (size <= 16) ? 2
                                              : 0;
  int bar = 24; // height of the top bar with the tick number
  int width = size * cell, height = size * cell + bar;

  GifFile gif(outfile + ".gif", width, height, delay);
  if (!gif.is_open())
  {
    return false;
  }

  Canvas img(width, height);
  for (int tick = 0; tick <= steps; tick++)
  {
    img.fill(0, 0, width, bar, TOP_BAR);
    img.number(tick, 6 + 4 * int(std::to_string(tick).size()), bar / 2, 2);

    for (int r = 0; r < size; r++)
    {
      for (int c = 0; c < size; c++)
      {
        int x0 = c * cell, y0 = bar + r * cell;
        img.fill(x0, y0, cell, cell, (r + c) % 2 == 0 ? GRASS_A : GRASS_B);

        AgentType type = get_type(Location{r, c});
        if (type == NONE)
        {
          continue;
        }
        // paint the agent's shape pixel by pixel, (dx, dy) measured from the cell center
        int h = cell * 3 / 7;
        for (int dy = -h; dy <= h; dy++)
        {
          for (int dx = -h; dx <= h; dx++)
          {
            bool inside = false;
            Color color = ACORN_C;
            if (type == ACORN)
            {
              inside = dx * dx + dy * dy <= (h - 3) * (h - 3);
            }
            else if (type == SQUL)
            {
              inside = true;
              color = SQUL_C;
            }
            else
            {
              inside = 4 * std::abs(dx) <= 3 * (h - dy); // triangle, wide at the top
              color = FOX_C;
            }
            if (inside)
            {
              img.set(x0 + cell / 2 + dx, y0 + cell / 2 + dy, color);
            }
          }
        }
        if (digit > 0)
        {
          int energy = simgrid.get_cell(Location{r, c})->get_energy();
          img.number(energy, x0 + cell / 2, y0 + cell / 2 - (type == FOX ? 2 * digit : 0), digit);
        }
      }
    }

    // the last frame stays on screen three times as long, so the loop is easy to follow
    if (!gif.add_frame(img, tick == steps ? 3 * delay : delay))
    {
      return false;
    }
    if (tick < steps)
    {
      update();
    }
  }

  return gif.close();
}

/*
Trace export (provided, no changes needed).

  si.export_trace(std::cout, 3);  // prints tick 0 and the 3 ticks after it (needs #include <iostream>)

This is the text version of export_animation; the frame format is described in Simulator.hpp.
The optional "visualize" build target uses it to write simulation_log.txt (see visualizer/README.txt).
*/
bool Simulator::export_trace(std::ostream &out, int steps)
{
  int size = simgrid.get_size();
  if (steps < 0 || size > MAX_GIF_GRID)
  {
    return false;
  }

  for (int tick = 0; tick <= steps; tick++)
  {
    // each line is built first and written in one piece, then flushed
    out << "TICK\t" + std::to_string(tick) + "\t" + (done() ? "1" : "0") + "\n"
        << std::flush;

    for (int r = 0; r < size; r++)
    {
      std::string line = "ROW\t" + std::to_string(r);
      for (int c = 0; c < size; c++)
      {
        char letter = '?';
        switch (get_type(Location{r, c}))
        {
        case ACORN:
          letter = 'A';
          break;
        case SQUL:
          letter = 'S';
          break;
        case FOX:
          letter = 'F';
          break;
        case NONE:
          letter = '.';
          break;
        }
        line += '\t';
        line += letter;
        // "?" marks an agent type with no agent stored in the cell
        if (letter != '.')
        {
          Agent *agent = simgrid.get_cell(Location{r, c});
          line += (agent == nullptr) ? "?" : std::to_string(agent->get_energy());
        }
      }
      out << line + "\n"
          << std::flush;
    }

    if (!out)
    {
      return false;
    }
    if (tick < steps)
    {
      update();
    }
  }

  return true;
}