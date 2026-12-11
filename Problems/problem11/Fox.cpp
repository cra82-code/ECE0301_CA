#include "Fox.hpp"

const int Fox::MOVES = 4;
const int Fox::MOVE_ENERGY = 7;

Fox::Fox()
{
  // TODO
  Energy = 7 * MOVE_ENERGY;
}

Fox::Fox(int e)
{
  // TODO
  Energy = e;
}

AgentType Fox::get_type() const
{
  // TODO
  return FOX;
}

int Fox::get_energy() const
{
  // TODO
  return Energy;
}

void Fox::energize(int e)
{
  // TODO
  Energy += e;
}

Direction Fox::action() const
{
  // TODO
  return State;
}

Direction Fox::next_action()
{
  // Returns the Next state
  // Fox state Depends on how many times it has currently gone UP
  // If its gone UP 3 times, then on the fourth time it will go left
  if (State == UP && State_Count == 2)
  {
    State_Count = 0;
    return State = LEFT;
  }
  else if (State == UP)
  {
    State_Count++;
    return State = UP;
  }
  else if (State == LEFT)
  {
    return State = UP;
  }
}

bool Fox::can_act() const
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

bool Fox::act()
{
  // TODO
  if (Energy > 0)
  {
    if (Energy >= 7)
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