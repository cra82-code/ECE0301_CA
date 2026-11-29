#include "CurrentDivider.hpp"

CurrentDivider::CurrentDivider(double current, double res[], int num_res) : Network(2, num_res + 1)
{
    if (num_res < 1)
    {
        throw std::invalid_argument("num_resistors is less than 1");
    }
    else
    {
        CurrentSource *cs = new CurrentSource();
        set_component(0, cs);
        set_component_value(0, current);
        connect_component_terminal_b(0, 1);
        connect_component_terminal_a(0, 0);
        for (int i = 0; i < num_res; i++)
        {
            Resistor *rs = new Resistor();
            set_component(i + 1, rs);

            connect_component_terminal_b(i + 1, 1);
            connect_component_terminal_a(i + 1, 0);
            set_component_value(i + 1, res[i]);
        }
        num_resistors = num_res;
        Update_Node_Voltage();
    }
}

int CurrentDivider::get_num_resistors() const
{
    return num_resistors;
}

double CurrentDivider::get_source_current() const
{
    return get_component_current(0);
}

double CurrentDivider::get_resistance(int idx) const
{
    if (idx < 0 || idx >= get_num_resistors())
    {
        throw std::out_of_range("index out of range");
    }

    return get_component_value(idx + 1);
}

double CurrentDivider::get_resistor_voltage() const
{
    return get_component_voltage(1);
}

double CurrentDivider::get_resistor_current(int idx) const
{
    if (idx < 0 || idx >= get_num_resistors())
    {
        throw std::out_of_range("index out of range");
    }

    return get_component_current(idx + 1);
}

void CurrentDivider::set_source_current(double current)
{
    set_component_value(0, current);
    Update_Node_Voltage();
}

void CurrentDivider::set_resistance(int idx, double res)
{
    if (idx < 0 || idx >= get_num_resistors())
    {
        throw std::out_of_range("index out of range");
    }
    set_component_value(idx + 1, res);
    Update_Node_Voltage();
}
void CurrentDivider::Update_Node_Voltage()
{
    set_node_voltage(0, 0);
    double total_resistance = 0;

    for (int i = 0; i < get_num_resistors(); i++)
    {
        total_resistance += 1 / get_resistance(i);
    }
    total_resistance = 1 / total_resistance;

    double node1_voltage = get_component_value(0) * total_resistance;
    set_node_voltage(1, node1_voltage);
}
