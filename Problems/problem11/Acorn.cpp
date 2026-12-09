#include "Acorn.hpp"

const int Acorn::PHOTO_ENERGY = 5;
const int Acorn::GROW_ENERGY = 20;
const int Acorn::MOVES = 4;

Acorn::Acorn()
{
    Energy = PHOTO_ENERGY;
}

Acorn::Acorn(int e)
{
    Energy = e;
}

AgentType Acorn::get_type() const
{
    return ACORN;
}

int Acorn::get_energy() const
{
    return Energy;
}

void Acorn::energize(int e)
{
    Energy += PHOTO_ENERGY + e;
}

Direction Acorn::action() const
{
    return State;
}

Direction Acorn::next_action()
{
    switch (State)
    {
    case LEFT:
        State = UP;
        return State;
        break;
    case UP:
        State = RIGHT;
        return State;
        break;
    case RIGHT:
        State = DOWN;
        return State;
        break;
    case DOWN:
        State = LEFT;
        return State;
        break;
    default:
        break;
    }
}

bool Acorn::can_act() const
{
    if (Energy >= GROW_ENERGY)
    {
        return true;
    }
    else
    {
        return false;
    }
}

bool Acorn::act()
{
    if (Energy >= GROW_ENERGY)
    {
        Energy -= GROW_ENERGY;
        State = next_action();
        return true;
    }
    else
    {
        return false;
    }
}