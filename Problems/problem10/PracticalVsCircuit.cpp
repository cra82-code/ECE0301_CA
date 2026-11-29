#include "PracticalVsCircuit.hpp"
#include <vector>
#include <math.h>
PracticalVsCircuit::PracticalVsCircuit(double source, double r_source, double r_load) : VoltageDivider(source, std::vector<double>{r_source, r_load}.data(), 2)
{
}

// Returns the terminal Voltage
double PracticalVsCircuit::get_source_voltage() const
{
    return VoltageDivider::get_source_voltage() - get_resistor_voltage(0);
}
// Sets the resistor load
void PracticalVsCircuit::set_load(double r_load)
{
    set_component_value(2, r_load);
}

double PracticalVsCircuit::get_load_power() const
{
    // Uses the load power equation and returns it
    return pow(get_component_voltage(2), 2) / pow(get_component_value(2), 2);
}

bool PracticalVsCircuit::maximum_power_transfer(double r_load)
{
    set_component_value(2, r_load);
    double threshold = 1e-9;
    double power_max = pow(VoltageDivider::get_source_voltage(), 2) / (4 * get_component_value(1));
    double power_load = pow(VoltageDivider::get_source_voltage(), 2) / (4 * r_load);
    // will be true if R_load and R_source are the same resistance for it to be maximum power
    if (abs(power_max - power_load) <= threshold)
    {
        return true;
    }
    else
    {
        return false;
    }
}