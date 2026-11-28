#include "VoltageDivider.hpp"

VoltageDivider::VoltageDivider(double voltage_Source, double resistanceVal[], int numResistors) : Network(3, 3)
{
    if (numResistors < 1)
    {
        throw std::invalid_argument("num_resistors is less than 1");
    }
    else
    {
        VoltageSource *vs = new VoltageSource();
        Resistor *rs1 = new Resistor();
        Resistor *rs2 = new Resistor();
        set_component(2, rs2);
        set_component(1, rs1);
        set_component(0, vs);

        connect_component_terminal_a(0, 0);
        connect_component_terminal_b(0, 1);
        connect_component_terminal_a(1, 2);
        connect_component_terminal_b(1, 1);
        connect_component_terminal_a(2, 0);
        connect_component_terminal_b(2, 2);
        set_component_value(0, voltage_Source);
        set_component_value(2, resistanceVal[1]);
        set_component_value(1, resistanceVal[0]);
        set_node_voltage(0, 0);
        set_node_voltage(1, voltage_Source);
        double node_voltage = voltage_Source * (resistanceVal[1] / (resistanceVal[1] + resistanceVal[0]));
        set_node_voltage(2, node_voltage);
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
    if (idx < 1 || idx > get_num_resistors() + 1)
    {
        throw std::out_of_range("index out of range");
    }

    return get_component_voltage(idx);
}

double VoltageDivider::get_resistance(int idx) const
{
    if (idx < 1 || idx > get_num_resistors() + 1)
    {
        throw std::out_of_range("index out of range");
    }

    return get_component_value(idx);
}

double VoltageDivider::get_loop_current() const
{
    return get_component_value(0) / (get_component_value(1) + get_component_value(2));
}

void VoltageDivider::set_source_voltage(double v)
{
    set_component_value(2, v);
    set_node_voltage(1, v);
    double node_voltage = v * (get_component_value(2) / (get_component_value(1) + get_component_value(2)));
    set_node_voltage(2, node_voltage);
}

void VoltageDivider::set_resistance(int idx, double r)
{
    if (idx < 1 || idx > get_num_resistors() + 1)
    {
        throw std::out_of_range("index out of range");
    }
    set_component_value(idx, r);
    double node_voltage = get_component_value(0) * (get_component_value(2) / (get_component_value(1) + get_component_value(2)));
    set_node_voltage(2, node_voltage);
}