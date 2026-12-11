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

void Simulator::update_acorn(Location loc)
{
  // Call Agent* for Acorn
  Agent *pacorn;
  // Returns an Agent* that points to an Acorn AgentType
  pacorn = simgrid.get_cell(loc);
  // If the acorn can't grow then let it gain an additional 5 energy.
  if (pacorn->can_act() == false)
  {
    pacorn->energize(0);
    return;
  }
  else
    // for loop that loops through all of Acorns four Moves
    // This also means that acorn has enough energy to grow
    for (int i = 0; i < Acorn::MOVES; i++)
    {
      // Gets acorns target location to grow
      Location target = loc_from_direction(loc, pacorn->action());
      // Checks if the location is still in bounds in the grid and is nullptr (means there's nothing on that block)
      if (in_bounds(target) && simgrid.get_cell(target) == nullptr)
      {
        // If it's inbounds and there's nothing there AND acorn has enough energy to grow
        // Then that cell or "block" on the grid will make a new acorn
        simgrid.set_cell(target, new Acorn());
        // pacorn->act() spends the energy required to grow and changes acorn's state
        pacorn->act();
        return;
      }
      // If not inbounds and nullptr, then acorn will just look towards its next direction/move
      pacorn->next_action();
    }
}

void Simulator::update_squirrel(Location loc)
{
  // Create squirrel ptr
  Agent *psqul;
  // Returns the address for the squirrel ptr to point to.
  psqul = simgrid.get_cell(loc);
  // if the squirrel doesn't have enough energy, it will "die" and get removed from the grid
  if (psqul->can_act() == false)
  {
    remove(loc);
    return;
  }
  else
  {
    // In the else which means squirrel has enough energy
    // Loops through the 2 Squirrel Moves
    for (int i = 0; i < Squirrel::MOVES; i++)
    {
      // Gets the location for squirrel's action
      Location check = loc_from_direction(loc, psqul->action());
      // Checks if it's inbounds in the grid or else it won't do anything
      if (in_bounds(check))
      {
        // If it's inbounds and the cell its trying to move next isn't empty then if statement will be true
        if (simgrid.get_cell(loc_from_direction(loc, psqul->action())) != nullptr)
        {
          // This ptr will see what kind of Ptr is stored at the location it's trying to move next
          Agent *acrn_ptr = simgrid.get_cell(loc_from_direction(loc, psqul->action()));
          // if the type is ACORN then the next few lines will run
          if (acrn_ptr->get_type() == ACORN)
          {
            // Squirrel will take energy from the acorn
            psqul->energize(acrn_ptr->get_energy());
            // Remove the acorn from the grid
            remove(check);
            // Moves squirrel
            simgrid.move(loc, check);
            // spends squirrels energy an changes it to the next state
            psqul->act();
            return;
          }
          else
          {
            // If it's not an ACORN, then the squirrel is blocked by something it can't consume so it will
            // look towards another direction
            psqul->next_action();
          }
        }
        else
        {
          // if it's nullptr, then squirrel will move to that spot
          simgrid.move(loc, check);
          // spend its energy
          psqul->act();
          return;
        }
      }
      else
      {
        // Not in bounds, will look towards another another direction
        psqul->next_action();
      }
    }
    // doesn't move at all but will still spend energy for being still.
    psqul->act();
  }
}

void Simulator::update_fox(Location loc)
{
  // Creates fox ptr
  Agent *pfox;
  // pfox gets the address of the fox agent
  pfox = simgrid.get_cell(loc);
  // checks whether the fox has enough energy
  if (pfox->can_act() == false)
  {
    // removes it if it's out of energy
    remove(loc);
    return;
  }
  else
  {
    // if it has enough energy the for loop runs for all its moves
    for (int i = 0; i < Fox::MOVES; i++)
    {
      // Checks the location of the fox's action
      Location check = loc_from_direction(loc, pfox->action());
      // Checks if it's inbounds
      if (in_bounds(check))
      {
        // checks to see if there's something there
        if (simgrid.get_cell(loc_from_direction(loc, pfox->action())) != nullptr)
        {
          // if there is, then squl_ptr will get the ptr of whatever is there.
          Agent *squl_ptr = simgrid.get_cell(check);
          // Then it will check its type and see if it's a SQUL
          if (squl_ptr->get_type() == SQUL)
          {
            // if its a squirrel the fox will get the energy of the squirrel and "kill" it
            pfox->energize(squl_ptr->get_energy());
            // removes the dead squirrel
            remove(check);
            // fox moves to the new location
            simgrid.move(loc, check);
            // spends the foxes energy for moving
            pfox->act();
            return;
          }
          else
          {
            // if it's not a squirrel, it's blocked so it checks another location
            pfox->next_action();
          }
        }
        else
        {
          // this means it's a nullptr so the fox will move to the empty cell
          simgrid.move(loc, loc_from_direction(loc, pfox->action()));
          // spends energy for moving
          pfox->act();
          return;
        }
      }
      else
      {
        // this means it's not inbounds so the fox will check another direction
        pfox->next_action();
      }
    }
    // doesn't move at all but will still spend energy for being still.
    pfox->act();
  }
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

AgentType Simulator::get_type(Location loc) const
{
  // TODO
  Agent *ptr;
  ptr = simgrid.get_cell(loc);
  if (ptr == nullptr)
  {
    return NONE;
  }
  else
  {
    return ptr->get_type();
  }
}

bool Simulator::set(Location loc, AgentType atype)
{
  // TODO
  Agent *ptr;
  if (simgrid.get_cell(loc) != nullptr)
  {
    return false;
  }
  else
  {
    switch (atype)
    {
    case ACORN:
      ptr = new Acorn();
      break;
    case SQUL:
      ptr = new Squirrel();
      break;
    case FOX:
      ptr = new Fox();
      break;
    default:
      return false;
    }
  }
  simgrid.set_cell(loc, ptr);
  return true;
}

bool Simulator::done() const
{
  int s = simgrid.get_size();
  for (int i = 0; i < s; i++)
  {
    for (int c = 0; c < s; c++)
    {
      Agent *ptr = simgrid.get_cell(Location{i, c});
      if (ptr != nullptr && ptr->get_type() != ACORN)
      {
        return false;
      }
    }
  }
  return true;
}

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

bool Simulator::energize(Location loc, int energy)
{
  if (simgrid.get_cell(loc) == nullptr)
  {
    return false;
  }
  simgrid.get_cell(loc)->energize(energy);
  return true;
}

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
  // same cell size and digit size as export_animation, so the picture matches the GIF
  int cell = (size <= 10) ? 56 : (size <= 16) ? 40
                                              : 20;
  int digit = (size <= 10) ? 3 : (size <= 16) ? 2
                                              : 0;
  int side = size * cell;
  Canvas img(side, side);

  for (int r = 0; r < size; r++)
  {
    for (int c = 0; c < size; c++)
    {
      int x0 = c * cell, y0 = r * cell;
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

  // the vector owns the pixels and frees them on every path out of this function
  std::vector<RGBPIXEL> pixels(std::size_t(side) * side);
  const uint8_t *rgba = img.data();
  for (std::size_t i = 0; i < pixels.size(); i++)
  {
    pixels[i] = RGBPIXEL{rgba[4 * i + 2], rgba[4 * i + 1], rgba[4 * i]};
  }

  return export_bmp(RGBIMAGEDATA{pixels.data(), side, side}, outfile);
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

bool Simulator::in_bounds(Location loc) const
{

  return loc.row >= 0 && loc.row < size() && loc.col >= 0 && loc.col < size();
}