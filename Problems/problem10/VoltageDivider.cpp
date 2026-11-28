#include "VoltageDivider.hpp"

VoltageDivider::VoltageDivider(double voltage_Source, double resistanceVal[], int numResistors) : Network(numResistors + 1, numResistors + 1)
{
    if (numResistors < 1)
    {
        throw std::invalid_argument("num_resistors is less than 1");
    }
    else
    {
        VoltageSource *vs = new VoltageSource();
        set_component(0, vs);
        connect_component_terminal_a(0, 0);
        connect_component_terminal_b(0, 1);
        set_component_value(0, voltage_Source);
        for (int i = 0; i < numResistors; i++)
        {
            Resistor *rs = new Resistor();
            set_component(i + 1, rs);
            if (i < numResistors - 1)
            {
                connect_component_terminal_b(i + 1, i + 1);
                connect_component_terminal_a(i + 1, i + 2);
                set_component_value(i + 1, resistanceVal[i]);
            }
            else
            {
                connect_component_terminal_b(i + 1, i + 1);
                connect_component_terminal_a(i + 1, 0);
                set_component_value(i + 1, resistanceVal[i]);
            }
        }
        set_node_voltage(0, 0);
        set_node_voltage(1, voltage_Source);
        double total_Resistance = 0;
        for (int i = 0; i < numResistors; i++)
        {
            total_Resistance += resistanceVal[i];
        }
        // set nodes
        for (int i = 0; i < numResistors - 1; i++)
        {
            double node_voltage = voltage_Source * (resistanceVal[i + 1] / total_Resistance);
            set_node_voltage(i + 2, node_voltage);
        }
        num_resistors = numResistors;
    }
}

int VoltageDivider::get_num_resistors() const
{
    return num_resistors;
}

double VoltageDivider::get_source_voltage() const
{
    return get_node_voltage(1);
}

double VoltageDivider::get_resistor_voltage(int idx) const
{
    if (idx < 1 || idx > get_num_resistors())
    {
        throw std::out_of_range("index out of range");
    }

    return get_component_voltage(idx + 1);
}

double VoltageDivider::get_resistance(int idx) const
{
    if (idx < 0 || idx > get_num_resistors())
    {
        throw std::out_of_range("index out of range");
    }

    return get_component_value(idx + 1);
}

double VoltageDivider::get_loop_current() const
{
    double Total_Resistance = 0.0;
    for (int i = 0; i < get_num_resistors(); i++)
    {
        Total_Resistance += get_component_value(i + 1);
    }

    return get_component_value(0) / (Total_Resistance);
}

void VoltageDivider::set_source_voltage(double v)
{
    double total_Resistance = 0;
    set_component_value(0, v);
    set_node_voltage(1, v);
    for (int i = 0; i < get_num_resistors(); i++)
    {
        total_Resistance += get_component_value(i + 1);
    }
    for (int i = 0; i < get_num_resistors() - 1; i++)
    {
        double node_voltage = v * (get_component_value(i + 2) / total_Resistance);
        set_node_voltage(i + 2, node_voltage);
    }
}

void VoltageDivider::set_resistance(int idx, double r)
{
    double total_Resistance = 0;
    if (idx < 1 || idx > get_num_resistors() + 1)
    {
        throw std::out_of_range("index out of range");
    }
    set_component_value(idx, r);
    for (int i = 0; i < get_num_resistors(); i++)
    {
        total_Resistance += get_component_value(i + 1);
    }
    for (int i = 0; i < get_num_resistors() - 1; i++)
    {
        double node_voltage = get_source_voltage() * (get_component_value(i + 2) / total_Resistance);
        set_node_voltage(i + 2, node_voltage);
    }
}