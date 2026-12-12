#define CATCH_CONFIG_MAIN
#include "catch.hpp"

#include <stdexcept>

#include "Agent.hpp"
#include "Acorn.hpp"
#include "Squirrel.hpp"
#include "Fox.hpp"
#include "Grid.hpp"
#include "Simulator.hpp"

// Provided test cases, in the order of the milestones: each group passes once that step is done.

// Milestone 1: Grid template
TEST_CASE("Simulator: Test Grid with ints", "[simulator]")
{
  Grid<int> g;
  REQUIRE(g.get_size() == Grid<int>::DEFAULT_SIZE);
  bool check = true;
  for (int r = 0; r < Grid<int>::DEFAULT_SIZE; r++)
  {
    for (int c = 0; c < Grid<int>::DEFAULT_SIZE; c++)
    {
      check = g.get_cell(Location{r, c}) == nullptr;
      if (!check)
      {
        break;
      }
    }
    if (!check)
    {
      break;
    }
  }
  REQUIRE(check);

  Location loc{5, 7};
  g.set_cell(loc, new int(5));
  REQUIRE(g.get_cell(Location{0, 0}) == nullptr);
  REQUIRE(*g.get_cell(loc) == 5);
}

TEST_CASE("Simulator: Test Grid with Agents", "[simulator]")
{
  Grid<Agent> g;
  REQUIRE(g.get_size() == Grid<Agent>::DEFAULT_SIZE);
  bool check = true;
  for (int r = 0; r < Grid<Agent>::DEFAULT_SIZE; r++)
  {
    for (int c = 0; c < Grid<Agent>::DEFAULT_SIZE; c++)
    {
      check = g.get_cell(Location{r, c}) == nullptr;
      if (!check)
      {
        break;
      }
    }
    if (!check)
    {
      break;
    }
  }
  REQUIRE(check);

  // test get out of bounds
  REQUIRE_THROWS_AS(g.get_cell(Location{Grid<Agent>::DEFAULT_SIZE, 0}), std::out_of_range);
  REQUIRE_THROWS_AS(g.get_cell(Location{0, Grid<Agent>::DEFAULT_SIZE}), std::out_of_range);

  // test size constructor
  int size = 20;
  Grid<Agent> g2(size);
  REQUIRE(g2.get_size() == size);
  for (int r = 0; r < size; r++)
  {
    for (int c = 0; c < size; c++)
    {
      check = g2.get_cell(Location{r, c}) == nullptr;
      if (!check)
      {
        break;
      }
    }
    if (!check)
    {
      break;
    }
  }
  REQUIRE(check);
  // test get out of bounds
  REQUIRE_THROWS_AS(g2.get_cell(Location{size, 0}), std::out_of_range);
  REQUIRE_THROWS_AS(g2.get_cell(Location{0, size}), std::out_of_range);

  // test set_cell
  Acorn *f = new Acorn();
  Location loc{10, 15};
  g2.set_cell(loc, f);
  REQUIRE(g2.get_cell(loc) == f);

  // test set out of bounds
  REQUIRE_THROWS_AS(g2.set_cell(Location{size, 0}, f), std::out_of_range);
  REQUIRE_THROWS_AS(g2.set_cell(Location{0, size}, f), std::out_of_range);

  // test move
  Location mov{11, 15};
  REQUIRE(g2.move(loc, mov));
  REQUIRE(g2.get_cell(mov) == f);
  // place a new agent at the "from" location, test that it can't move onto f
  Acorn *f2 = new Acorn();
  g2.set_cell(loc, f2);
  REQUIRE_FALSE(g2.move(loc, mov));

  // test clear
  g2.clear();
  for (int r = 0; r < size; r++)
  {
    for (int c = 0; c < size; c++)
    {
      check = g2.get_cell(Location{r, c}) == nullptr;
      if (!check)
      {
        break;
      }
    }
    if (!check)
    {
      break;
    }
  }
  REQUIRE(check);

  // test resize
  int new_size = 30;
  g2.resize(new_size);
  for (int r = 0; r < new_size; r++)
  {
    for (int c = 0; c < new_size; c++)
    {
      check = g2.get_cell(Location{r, c}) == nullptr;
      if (!check)
      {
        break;
      }
    }
    if (!check)
    {
      break;
    }
  }
  REQUIRE(check);

  // Agents are deleted by clear() and resize().
}

// Milestone 1: Simulator construction (needs only Grid<Agent> simgrid)
TEST_CASE("Simulator: Test Simulator construction", "[simulator]")
{
  // default construction
  Simulator si;
  REQUIRE(si.size() == Grid<Agent>::DEFAULT_SIZE);

  // invalid size should throw due to grid
  REQUIRE_THROWS_AS(Simulator(-1), std::invalid_argument);
}

// Milestone 2, Step 2a: Acorn class
TEST_CASE("Simulator: Test Acorn energy", "[simulator]")
{
  Acorn a;
  REQUIRE(a.get_type() == ACORN);
  REQUIRE(a.get_energy() == Acorn::PHOTO_ENERGY);
  REQUIRE_FALSE(a.can_act());

  a.energize(0);
  REQUIRE(a.get_energy() == 2 * Acorn::PHOTO_ENERGY);
  a.energize(0);
  REQUIRE(a.get_energy() == 3 * Acorn::PHOTO_ENERGY);
  a.energize(0);
  REQUIRE(a.get_energy() == 4 * Acorn::PHOTO_ENERGY);
  a.energize(0);
  REQUIRE(a.get_energy() == 5 * Acorn::PHOTO_ENERGY);
}

TEST_CASE("Simulator: Test Acorn energy constructor", "[simulator]")
{

  int start = 5 * Acorn::PHOTO_ENERGY;
  Acorn a(start);
  REQUIRE(a.get_type() == ACORN);
  REQUIRE(a.get_energy() == start);
  REQUIRE(a.action() == LEFT);
  REQUIRE(a.act());
  REQUIRE(a.get_energy() == start - Acorn::GROW_ENERGY);
  REQUIRE(a.action() == UP);
  a.energize(0);
  REQUIRE(a.get_energy() == start - Acorn::GROW_ENERGY + Acorn::PHOTO_ENERGY);
}

TEST_CASE("Simulator: Test Acorn actions", "[simulator]")
{
  Acorn a;
  a.energize(4 * Acorn::GROW_ENERGY);
  // test actions
  REQUIRE(a.action() == LEFT);
  REQUIRE(a.can_act());
  REQUIRE(a.act());
  a.energize(Acorn::GROW_ENERGY);
  REQUIRE(a.action() == UP);
  REQUIRE(a.can_act());
  REQUIRE(a.act());
  a.energize(Acorn::GROW_ENERGY);
  REQUIRE(a.action() == RIGHT);
  REQUIRE(a.can_act());
  REQUIRE(a.act());
  a.energize(Acorn::GROW_ENERGY);
  REQUIRE(a.action() == DOWN);
  REQUIRE(a.can_act());
  REQUIRE(a.act());
  a.energize(Acorn::GROW_ENERGY);
  REQUIRE(a.action() == LEFT);

  // test next_action
  REQUIRE(a.next_action() == UP);
  REQUIRE(a.action() == UP);
  REQUIRE(a.next_action() == RIGHT);
  REQUIRE(a.action() == RIGHT);
  REQUIRE(a.next_action() == DOWN);
  REQUIRE(a.action() == DOWN);
  REQUIRE(a.next_action() == LEFT);
  REQUIRE(a.action() == LEFT);
}

// Milestone 2, Step 2b: Simulator with Acorns
TEST_CASE("Simulator: Test Simulator set Acorn", "[simulator]")
{
  Simulator si;
  // test done state, should be done if empty
  REQUIRE(si.done());

  // add acorn
  Location acorn_loc = Location{1, 1};
  REQUIRE(si.set(acorn_loc, ACORN));
  REQUIRE(si.get_type(acorn_loc) == ACORN);

  // cannot stack agents
  REQUIRE_FALSE(si.set(acorn_loc, ACORN));
  // cannot add invalid agent type
  REQUIRE_FALSE(si.set(Location{0, 0}, NONE));

  // test done - should be done if only acorn
  REQUIRE(si.done());

  // example of exporting an image of the simulation grid state
  si.export_image("output.bmp");
}

TEST_CASE("Simulator: Test Simulator Acorn actions", "[simulator]")
{
  Simulator si;
  Location acorn_loc = Location{5, 5};
  REQUIRE(si.set(acorn_loc, ACORN));
  si.export_image("acorn0.bmp"); // initial state
  // Test energize and update (growth), which should create an acorn in an adjacent cell.
  si.energize(acorn_loc, 4 * Acorn::GROW_ENERGY);
  si.update(); // grow left
  si.export_image("acorn1.bmp");
  REQUIRE(si.get_type(acorn_loc) == ACORN); // original stays
  Location left_cell{acorn_loc.row, acorn_loc.col - 1};
  REQUIRE(si.get_type(left_cell) == ACORN); // new growth
  si.update();                              // grow up
  si.export_image("acorn2.bmp");
  REQUIRE(si.get_type(acorn_loc) == ACORN); // original stays
  Location up_cell{acorn_loc.row - 1, acorn_loc.col};
  REQUIRE(si.get_type(up_cell) == ACORN); // new growth
  si.update();                            // grow right
  si.export_image("acorn3.bmp");
  REQUIRE(si.get_type(acorn_loc) == ACORN); // original stays
  Location right_cell{acorn_loc.row, acorn_loc.col + 1};
  REQUIRE(si.get_type(right_cell) == ACORN); // new growth
  si.update();                               // grow down
  si.export_image("acorn4.bmp");
  REQUIRE(si.get_type(acorn_loc) == ACORN); // original stays
  Location down_cell{acorn_loc.row + 1, acorn_loc.col};
  REQUIRE(si.get_type(down_cell) == ACORN); // new growth

  Simulator si_cp;
  Location acorn_loc_cp = Location{5, 5};
  REQUIRE(si_cp.set(acorn_loc_cp, ACORN));
  si_cp.energize(acorn_loc_cp, 4 * Acorn::GROW_ENERGY);
  si_cp.export_animation("acorn_animation", 5); // the same start, 5 steps, exported as a gif
}

TEST_CASE("Simulator: Test Simulator Acorn set and remove", "[simulator]")
{
  Simulator si;
  Location acorn_loc = Location{1, 1};
  Location left_cell{acorn_loc.row, acorn_loc.col - 1};
  Location up_cell{acorn_loc.row - 1, acorn_loc.col};
  REQUIRE(si.set(acorn_loc, ACORN));
  si.energize(acorn_loc, 2 * Acorn::GROW_ENERGY);
  si.update(); // grow left
  si.update(); // grow up
  // test remove
  REQUIRE_FALSE(si.remove(Location{0, 0})); // no agent here
  REQUIRE(si.remove(acorn_loc));
  REQUIRE(si.get_type(acorn_loc) == NONE);
  REQUIRE(si.remove(left_cell));
  REQUIRE(si.get_type(left_cell) == NONE);
  REQUIRE(si.remove(up_cell));
  REQUIRE(si.get_type(up_cell) == NONE);
}

// Milestone 3, Step 3a: Squirrel class
TEST_CASE("Simulator: Test Squirrel actions", "[simulator]")
{
  Squirrel s;
  int start = 4 * Squirrel::MOVE_ENERGY;
  REQUIRE(s.get_type() == SQUL);
  REQUIRE(s.get_energy() == start);
  REQUIRE(s.action() == UP);
  REQUIRE(s.act());
  REQUIRE(s.get_energy() == start - Squirrel::MOVE_ENERGY);
  REQUIRE(s.action() == LEFT);
  REQUIRE(s.act());
  REQUIRE(s.get_energy() == start - 2 * Squirrel::MOVE_ENERGY);
  REQUIRE(s.action() == UP);
  REQUIRE(s.act());
  REQUIRE(s.get_energy() == start - 3 * Squirrel::MOVE_ENERGY);
  REQUIRE(s.action() == LEFT);
  REQUIRE(s.act());
  REQUIRE(s.get_energy() == 0);

  // test next action
  REQUIRE(s.action() == UP);
  REQUIRE(s.next_action() == LEFT);
  REQUIRE(s.action() == LEFT);
  REQUIRE(s.next_action() == UP);
}

TEST_CASE("Simulator: Test more Squirrel actions", "[simulator]")
{
  // test energy constructor and movement below MOVE_ENERGY
  Squirrel s(Squirrel::MOVE_ENERGY - 1);
  REQUIRE(s.get_type() == SQUL);
  REQUIRE(s.get_energy() == Squirrel::MOVE_ENERGY - 1);
  REQUIRE(s.action() == UP);
  REQUIRE(s.act());
  REQUIRE(s.get_energy() == 0);

  // test energize
  s.energize(2 * Squirrel::MOVE_ENERGY);
  REQUIRE(s.action() == LEFT);
  REQUIRE(s.act());
  REQUIRE(s.get_energy() == Squirrel::MOVE_ENERGY);
  REQUIRE(s.action() == UP);
}

// Milestone 3, Step 3b: Simulator with Squirrels
TEST_CASE("Simulator: Test Simulator Squirrel movement", "[simulator]")
{
  // test update (squirrel movement)
  Simulator si;
  Location squirrel_start = Location{4, 5};
  REQUIRE(si.set(squirrel_start, SQUL));
  REQUIRE(si.get_type(squirrel_start) == SQUL);

  // simulation is not done because there is squirrel
  REQUIRE_FALSE(si.done());
  si.export_image("squl0.bmp"); // initial state

  // test that squirrel moves and previous cell is cleared on move
  si.update(); // squirrel moves up
  si.export_image("squl1.bmp");
  Location squirrel_move_1{squirrel_start.row - 1, squirrel_start.col};
  REQUIRE(si.get_type(squirrel_move_1) == SQUL);
  REQUIRE(si.get_type(squirrel_start) == NONE);

  si.update(); // squirrel moves left
  si.export_image("squl2.bmp");
  Location squirrel_move_2{squirrel_start.row - 1, squirrel_start.col - 1};
  REQUIRE(si.get_type(squirrel_move_2) == SQUL);
  REQUIRE(si.get_type(squirrel_move_1) == NONE);
  REQUIRE(si.get_type(squirrel_start) == NONE);

  si.update(); // squirrel moves up
  si.export_image("squl3.bmp");
  Location squirrel_move_3{squirrel_start.row - 2, squirrel_start.col - 1};
  REQUIRE(si.get_type(squirrel_move_3) == SQUL);
  REQUIRE(si.get_type(squirrel_move_2) == NONE);
  REQUIRE(si.get_type(squirrel_move_1) == NONE);
  REQUIRE(si.get_type(squirrel_start) == NONE);

  si.update(); // squirrel moves left
  si.export_image("squl4.bmp");
  Location squirrel_move_4{squirrel_start.row - 2, squirrel_start.col - 2};
  REQUIRE(si.get_type(squirrel_move_4) == SQUL);
  REQUIRE(si.get_type(squirrel_move_3) == NONE);
  REQUIRE(si.get_type(squirrel_move_2) == NONE);
  REQUIRE(si.get_type(squirrel_move_1) == NONE);
  REQUIRE(si.get_type(squirrel_start) == NONE);
  si.update(); // squirrel "dies"
  si.export_image("squl5.bmp");

  Simulator si_cp;
  Location squirrel_start_cp = Location{4, 5};
  REQUIRE(si_cp.set(squirrel_start_cp, SQUL));
  si_cp.export_animation("squl_animation", 6); // the same start, 6 steps, exported as a gif
}

// Milestone 4: Fox
TEST_CASE("Simulator: Fox animation (add your own REQUIRE statements)", "[simulator]")
{
  // a fox catches a squirrel, then an acorn blocks it
  Simulator si(5);
  REQUIRE(si.set(Location{4, 2}, FOX));
  REQUIRE(si.set(Location{3, 3}, SQUL));
  REQUIRE(si.set(Location{1, 2}, ACORN));

  si.update(); // tick 1: squirrel UP, fox UP
  REQUIRE(si.get_type(Location{3, 2}) == FOX);
  REQUIRE(si.get_type(Location{2, 3}) == SQUL);
  REQUIRE(si.get_type(Location{4, 2}) == NONE);
  REQUIRE(si.get_type(Location{3, 3}) == NONE);

  si.update(); // tick 2: squirrel LEFT, fox UP onto it and eats it
  REQUIRE(si.get_type(Location{2, 2}) == FOX);
  REQUIRE(si.get_type(Location{2, 3}) == NONE);
  REQUIRE(si.get_type(Location{3, 2}) == NONE);
  REQUIRE_FALSE(si.done()); // fox still alive

  si.update(); // tick 3: UP is the acorn, fox goes LEFT
  REQUIRE(si.get_type(Location{2, 1}) == FOX);
  REQUIRE(si.get_type(Location{1, 2}) == ACORN);
  REQUIRE(si.get_type(Location{2, 2}) == NONE);

  si.update(); // tick 4: acorn grows LEFT, UP blocked again, fox goes LEFT
  REQUIRE(si.get_type(Location{1, 1}) == ACORN);
  REQUIRE(si.get_type(Location{2, 0}) == FOX);
  REQUIRE(si.get_type(Location{2, 1}) == NONE);

  si.update(); // tick 5: UP into column 0
  REQUIRE(si.get_type(Location{1, 0}) == FOX);
  REQUIRE(si.get_type(Location{2, 0}) == NONE);

  si.update(); // tick 6: UP into the corner
  REQUIRE(si.get_type(Location{0, 0}) == FOX);
  REQUIRE(si.get_type(Location{1, 0}) == NONE);

  si.update(); // tick 7: stuck in the corner, still there
  REQUIRE(si.get_type(Location{0, 0}) == FOX);

  // the acorns were never eaten
  REQUIRE(si.get_type(Location{1, 1}) == ACORN);
  REQUIRE(si.get_type(Location{1, 2}) == ACORN);

  // same setup again, just to record the GIF
  Simulator si_cp(5);
  REQUIRE(si_cp.set(Location{4, 2}, FOX));
  REQUIRE(si_cp.set(Location{3, 3}, SQUL));
  REQUIRE(si_cp.set(Location{1, 2}, ACORN));
  si_cp.export_animation("fox_animation", 7, 90);
}

// The whole park from the top of the problem statement.
// Once Fox works, build/my_park.gif should match that animation tick for tick.
TEST_CASE("Simulator: the whole park", "[simulator]")
{
  Simulator si(9);
  Location acorns[6] = {{2, 6}, {5, 2}, {6, 6}, {3, 3}, {7, 4}, {1, 2}};
  int extra[6] = {10, 5, 10, 0, -5, 5};
  for (int i = 0; i < 6; i++)
  {
    REQUIRE(si.set(acorns[i], ACORN));
    // Acorn::energize adds PHOTO_ENERGY plus the argument, so -5 leaves the energy unchanged
    REQUIRE(si.energize(acorns[i], extra[i]));
  }
  REQUIRE(si.set(Location{8, 7}, SQUL));
  REQUIRE(si.set(Location{7, 3}, SQUL));
  REQUIRE(si.set(Location{4, 7}, SQUL));
  REQUIRE(si.set(Location{8, 5}, FOX));
  REQUIRE(si.set(Location{6, 8}, FOX));
  si.export_animation("my_park", 18, 45);
}

// my test cases

// grid constructor and resize() cannot accept 0 or less
TEST_CASE("Grid: invalid sizes", "[grid]")
{
  REQUIRE_THROWS_AS(Grid<int>(0), std::invalid_argument);
  REQUIRE_THROWS_AS(Grid<int>(-20), std::invalid_argument);

  Grid<int> g(5);
  REQUIRE_THROWS_AS(g.resize(0), std::invalid_argument);
  REQUIRE_THROWS_AS(g.resize(-2), std::invalid_argument);
}

// resize keeps old contents and can be shirnking/growing
TEST_CASE("Grid: resize", "[grid]")
{
  Grid<int> g(5);
  g.set_cell(Location{4, 4}, new int(3));

  g.resize(2);
  REQUIRE(g.get_size() == 2);
  REQUIRE(g.get_cell(Location{1, 1}) == nullptr);
  REQUIRE_THROWS_AS(g.get_cell(Location{4, 4}), std::out_of_range);

  g.resize(6);
  REQUIRE(g.get_size() == 6);
  REQUIRE(g.get_cell(Location{4, 4}) == nullptr);
  g.set_cell(Location{5, 5}, new int(4));
  REQUIRE(*g.get_cell(Location{5, 5}) == 4);
}

//cannot move off grid
TEST_CASE("Grid: move out of range throws", "[grid]")
{
  Grid<int> g(3);
  g.set_cell(Location{1, 1}, new int(1));
  REQUIRE_THROWS_AS(g.move(Location{1, 1}, Location{3, 1}), std::out_of_range);
  REQUIRE_THROWS_AS(g.move(Location{1, 1}, Location{1, -1}), std::out_of_range);
  REQUIRE_THROWS_AS(g.move(Location{5, 5}, Location{1, 0}), std::out_of_range);
  REQUIRE(*g.get_cell(Location{1, 1}) == 1);
}

//energy must be above grow_energy
TEST_CASE("Acorn: energy", "[acorn]")
{
  // acorn below GROW_ENERGY does nothing
  Acorn a;
  REQUIRE_FALSE(a.can_act());
  REQUIRE_FALSE(a.act());
  REQUIRE(a.get_energy() == Acorn::PHOTO_ENERGY);
  REQUIRE(a.action() == LEFT);
}

//growing only uses GROW_ENERGY not all energy
TEST_CASE("Acorn: leftover energy survives growing", "[acorn]")
{
  Acorn a(Acorn::GROW_ENERGY + 7);
  REQUIRE(a.act());
  REQUIRE(a.get_energy() == 7);
}

// should add to current energy
TEST_CASE("Acorn: energize adds PHOTO_ENERGY plus the argument", "[acorn]")
{
  Acorn a(0);
  a.energize(10);
  REQUIRE(a.get_energy() == Acorn::PHOTO_ENERGY + 10);
}

// squirrel does nothing
TEST_CASE("Squirrel: zero energy cannot act", "[squirrel]")
{
  Squirrel s(0);
  REQUIRE_FALSE(s.can_act());
  REQUIRE_FALSE(s.act());
  REQUIRE(s.get_energy() == 0);
  REQUIRE(s.action() == UP); // direction unchanged
}

// energize accumlates
TEST_CASE("Squirrel: energize accumulates", "[squirrel]")
{
  Squirrel s;
  s.energize(3);
  REQUIRE(s.get_energy() == 4 * Squirrel::MOVE_ENERGY + 3);
  s.energize(10);
  REQUIRE(s.get_energy() == 4 * Squirrel::MOVE_ENERGY + 13);
}

// fox defaults with energy and direction
TEST_CASE("Fox: defaults", "[fox]")
{
  Fox f;
  REQUIRE(f.get_type() == FOX);
  REQUIRE(f.get_energy() == 7 * Fox::MOVE_ENERGY);
  REQUIRE(f.action() == UP);
  REQUIRE(f.can_act());
}

// fox movement order
TEST_CASE("Fox: next_action sequence", "[fox]")
{
  Fox f;
  REQUIRE(f.next_action() == UP);
  REQUIRE(f.next_action() == UP);
  REQUIRE(f.next_action() == LEFT);
  REQUIRE(f.next_action() == UP);
  REQUIRE(f.get_energy() == 7 * Fox::MOVE_ENERGY);
}

// energy cannot go lower than 0
TEST_CASE("Fox: energy clamps at zero", "[fox]")
{
  Fox low(Fox::MOVE_ENERGY - 1);
  REQUIRE(low.act());
  REQUIRE(low.get_energy() == 0);
  REQUIRE_FALSE(low.can_act());
  REQUIRE_FALSE(low.act());
}

// done is true for empty or acorn only grid
//clear emptes everything
TEST_CASE("Simulator: done and clear", "[sim]")
{
  Simulator si(3);
  REQUIRE(si.done());
  REQUIRE(si.set(Location{0, 0}, ACORN));
  REQUIRE(si.done()); // still done since only acorns
  REQUIRE(si.set(Location{2, 2}, SQUL));
  REQUIRE_FALSE(si.done());
  REQUIRE(si.set(Location{1, 1}, FOX));
  si.clear();
  REQUIRE(si.done());
  REQUIRE(si.get_type(Location{0, 0}) == NONE);
  REQUIRE(si.get_type(Location{2, 2}) == NONE);
  REQUIRE(si.get_type(Location{1, 1}) == NONE);
}

// acorn gain sun for ticks and then grows left
TEST_CASE("Simulator: acorn photosynthesizes and grows", "[sim]")
{
  Simulator si(5);
  Location c{2, 2};
  Location left{2, 1};
  REQUIRE(si.set(c, ACORN));
  for (int i = 0; i < 3; i++)
  {
    si.update();
    REQUIRE(si.get_type(left) == NONE);
  }
  si.update(); // 20: grows LEFT
  REQUIRE(si.get_type(left) == ACORN);
  REQUIRE(si.get_type(Location{1, 2}) == NONE);
}

TEST_CASE("Simulator: fox eats a squirrel and gets energy", "[sim]")
{
  Simulator si(3);
  REQUIRE(si.set(Location{0, 0}, SQUL));
  REQUIRE(si.set(Location{1, 0}, FOX));
  si.update();
  // fox eats the squirrel in the corner
  REQUIRE(si.get_type(Location{0, 0}) == FOX);
  REQUIRE(si.get_type(Location{1, 0}) == NONE);
  REQUIRE(si.done() == false);

  for (int i = 0; i < 9; i++)
  {
    si.update();
    REQUIRE(si.get_type(Location{0, 0}) == FOX);
  }
  si.update();
  REQUIRE(si.get_type(Location{0, 0}) == NONE);
}

TEST_CASE("Simulator: two stacked squirrels", "[sim]")
{
  Simulator si(3);
  Location upper{0, 2};
  Location lower{1, 2};
  REQUIRE(si.set(upper, SQUL));
  REQUIRE(si.set(lower, SQUL));

  si.update();
  REQUIRE(si.get_type(Location{0, 1}) == SQUL); // upper, moved LEFT
  REQUIRE(si.get_type(Location{0, 2}) == SQUL); // lower, moved UP
  REQUIRE(si.get_type(Location{1, 2}) == NONE);
  REQUIRE(si.get_type(Location{0, 0}) == NONE);

  // both squirrels move left, other cells are now empty
  si.update();
  REQUIRE(si.get_type(Location{0, 0}) == SQUL);
  REQUIRE(si.get_type(Location{0, 1}) == SQUL);
  REQUIRE(si.get_type(Location{0, 2}) == NONE);
  REQUIRE(si.get_type(Location{1, 0}) == NONE);
  REQUIRE(si.get_type(Location{1, 1}) == NONE);
  REQUIRE(si.get_type(Location{1, 2}) == NONE);
}

TEST_CASE("Simulator: fox with acorn above and squirrel left", "[sim]")
{
  Simulator si(3);
  Location acorn{1, 1};
  Location fox{2, 1};
  Location squl{2, 0};
  REQUIRE(si.set(acorn, ACORN));
  REQUIRE(si.set(fox, FOX));
  REQUIRE(si.set(squl, SQUL));

  // acorn photosynthesizes and doesn't move
  // squirrel moves up and fox is blocked so it moves left
  si.update();

  REQUIRE(si.get_type(Location{1, 1}) == ACORN); // acorn never eaten
  REQUIRE(si.get_type(Location{1, 0}) == SQUL);  // squirrel moved UP
  REQUIRE(si.get_type(Location{2, 0}) == FOX);   // fox moved LEFT into the vacated cell
  REQUIRE(si.get_type(Location{2, 1}) == NONE);  // other cells are empty now
  REQUIRE(si.get_type(Location{0, 0}) == NONE);
  REQUIRE(si.get_type(Location{0, 1}) == NONE);
  REQUIRE(si.get_type(Location{0, 2}) == NONE);
  REQUIRE(si.get_type(Location{1, 2}) == NONE);
  REQUIRE(si.get_type(Location{2, 2}) == NONE);
}