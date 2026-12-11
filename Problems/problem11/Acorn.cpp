#include "Acorn.hpp"

const int Acorn::PHOTO_ENERGY = 5;
const int Acorn::GROW_ENERGY = 20;
const int Acorn::MOVES = 4;

Acorn::Acorn()
{ // Defualt Energy is PHOTO_ENERGY
    Energy = PHOTO_ENERGY;
}

Acorn::Acorn(int e)
{ // Initalizes Energy with e
    Energy = e;
}

AgentType Acorn::get_type() const
{ // Returns the AgentType
    return ACORN;
}

int Acorn::get_energy() const
{ // Returns Energy
    return Energy;
}

void Acorn::energize(int e)
{ // Adds Energy to the acorn with e and also PHOTO_ENRGY (Every tick)
    Energy += PHOTO_ENERGY + e;
}

Direction Acorn::action() const
{ // Returns the Direction Acorn is currently on
    return State;
}

Direction Acorn::next_action()
{ // Returns Acorns next Direction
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
{ // If It's Energy is equivalent or greater than the Energy required to grow,
    // Then it will return true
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
{ // This performs the action of the previous funtion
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