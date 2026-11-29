#include "VoltageDivider.hpp"
// Voltage Divider constructor, constructs voltage divider object and uses Network constructor to establish the amount of components and nodes
VoltageDivider::VoltageDivider(double voltage_Source, double resistanceVal[], int numResistors) : Network(numResistors + 1, numResistors + 1)
{
    if (numResistors < 1)
    {
        throw std::invalid_argument("num_resistors is less than 1");
    }
    else
    {
        // Creates voltage source dynamically allocated array object
        VoltageSource *vs = new VoltageSource();
        // Establishes the first component as a voltage source object
        set_component(0, vs);
        // connects the terminals , first point is the component index and then it's the node index.
        connect_component_terminal_a(0, 0);
        connect_component_terminal_b(0, 1);
        // sets component value
        set_component_value(0, voltage_Source);
        for (int i = 0; i < numResistors; i++)
        {
            // This whole loop basically will create the amount of resistor objects you need
            // It will then connect the terminals and set the values for all of them, that come from resistanceVal[]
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
                // This is the last component, it's always connected to ground at the a terminal and b is connected to the previous node
                connect_component_terminal_b(i + 1, i + 1);
                connect_component_terminal_a(i + 1, 0);
                set_component_value(i + 1, resistanceVal[i]);
            }
        }
        num_resistors = numResistors;
        // updates nodal voltages
        update_node_voltage();
    }
}

int VoltageDivider::get_num_resistors() const
{
    return num_resistors;
}

double VoltageDivider::get_source_voltage() const
{
    // gets source voltage which is at node 1
    return get_node_voltage(1);
}

double VoltageDivider::get_resistor_voltage(int idx) const
{
    if (idx < 0 || idx >= get_num_resistors())
    {
        throw std::out_of_range("index out of range");
    }

    return get_component_voltage(idx + 1);
}

double VoltageDivider::get_resistance(int idx) const
{
    if (idx < 0 || idx >= get_num_resistors())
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
    // uses ohms law to find the current in the loop
    return get_component_value(0) / (Total_Resistance);
}

void VoltageDivider::set_source_voltage(double v)
{
    // sets a new source voltage (component index 0) at the newest value
    set_component_value(0, v);
    // reupdates the nodal voltages
    update_node_voltage();
}

void VoltageDivider::set_resistance(int idx, double r)
{
    if (idx < 0 || idx >= get_num_resistors())
    {
        throw std::out_of_range("index out of range");
    }
    set_component_value(idx + 1, r);
    // sets new resistance and reupdates the nodal voltages
    update_node_voltage();
}

void VoltageDivider::update_node_voltage()
{
    // Created to make updating the nodal voltages easier
    double voltage = get_component_value(0); // Source voltage
    double total = 0;
    for (int i = 1; i <= get_num_resistors(); i++)
    {
        total += get_component_value(i);
    }
    // sets new nodal voltages for the ground and source
    set_node_voltage(0, 0);
    set_node_voltage(1, voltage);

    double node_voltage = voltage;
    for (int i = 2; i <= get_num_resistors(); i++)
    {
        // Nodal voltages are found by subtracting the resistor voltages between the node
        // This takes the entire nodal voltage and subtracts it from the next resistors voltage to
        // find the node's voltage between them and then will take that new value and subtract it to
        // the upcoming resistor's voltage to find the next node's voltage
        node_voltage -= voltage * get_component_value(i - 1) / total;
        set_node_voltage(i, node_voltage);
    }
}