#include "Squirrel.hpp"

const int Squirrel::MOVES = 2;
const int Squirrel::MOVE_ENERGY = 5;

Squirrel::Squirrel()
{
  // TODO
  Energy = 4 * MOVE_ENERGY;
}

Squirrel::Squirrel(int e)
{
  // TODO
  Energy = e;
}

AgentType Squirrel::get_type() const
{
  // TODO
  return SQUL;
}

int Squirrel::get_energy() const
{
  // TODO
  return Energy;
}

void Squirrel::energize(int e)
{
  // TODO
  Energy += e;
}

Direction Squirrel::action() const
{
  // TODO
  return State;
}

Direction Squirrel::next_action()
{
  // TODO
  switch (State)
  {
  case UP:
    State = LEFT;
    return State;
    break;
  case LEFT:
    State = UP;
    return State;
    break;
  default:
    break;
  }
}

bool Squirrel::can_act() const
{
  // TODO
  if (Energy > 0)
  {
    return true;
  }
  else
  {
    return false;
  }
}

bool Squirrel::act()
{
  // TODO
  if (Energy > 0)
  {
    if (Energy >= 5)
    {
      Energy -= MOVE_ENERGY;
    }
    else
    {
      Energy = 0;
    }
    State = next_action();
    return true;
  }
  return false;
}