#define CATCH_CONFIG_MAIN
#include "catch.hpp"

#include <stdexcept>
#include <cmath>

#include "Node.hpp"
#include "Component.hpp"
#include "VoltageSource.hpp"
#include "CurrentSource.hpp"
#include "Resistor.hpp"

#include "Network.hpp"
#include "VoltageDivider.hpp"
#include "CurrentDivider.hpp"
#include "PracticalVsCircuit.hpp"

const double THRESHOLD = 1e-9;

bool compare_double(double val1, double val2)
{
  double diff = std::abs(val1 - val2);
  return (diff <= THRESHOLD);
}

// VoltageSource class unit tests
TEST_CASE("Network: Test VoltageSource", "[network]")
{
  VoltageSource vs;

  // test inherited behavior
  REQUIRE(vs.get_node_a() == nullptr);
  REQUIRE(vs.get_node_b() == nullptr);

  Node *node1ptr = new Node();
  Node *node2ptr = new Node();
  REQUIRE_NOTHROW(vs.set_node_a(node1ptr));
  REQUIRE_NOTHROW(vs.set_node_b(node2ptr));
  REQUIRE(vs.get_node_a() == node1ptr);
  REQUIRE(vs.get_node_b() == node2ptr);
  REQUIRE(compare_double(vs.get_voltage(), 0));

  // test source voltage, should start as 0 from Component default
  double voltage = 3.3;
  REQUIRE(compare_double(vs.get_voltage(), 0));
  vs.set_value(voltage);
  // source voltage should be independent of node voltages
  REQUIRE(compare_double(vs.get_voltage(), voltage));

  // construct with pointers, test that source voltage is separate from terminal voltages
  double v1 = 5.2, v2 = 1.3;
  node1ptr->set_voltage(v1);
  node2ptr->set_voltage(v2);
  VoltageSource vs2(node1ptr, node2ptr);
  REQUIRE(compare_double(vs2.get_voltage(), 0));
  vs2.set_value(-voltage);
  REQUIRE(compare_double(vs2.get_voltage(), -voltage));

  delete node1ptr;
  delete node2ptr;
}

// CurrentSource class unit tests
TEST_CASE("Network: Test CurrentSource", "[network]")
{
  // test inherited behavior
  CurrentSource cs;

  REQUIRE(cs.get_node_a() == nullptr);
  REQUIRE(cs.get_node_b() == nullptr);
  REQUIRE_THROWS_AS(cs.get_voltage(), std::logic_error);

  Node *node1ptr = new Node();
  Node *node2ptr = new Node();
  REQUIRE_NOTHROW(cs.set_node_a(node1ptr));
  REQUIRE_NOTHROW(cs.set_node_b(node2ptr));
  REQUIRE(cs.get_node_a() == node1ptr);
  REQUIRE(cs.get_node_b() == node2ptr);
  REQUIRE(compare_double(cs.get_voltage(), 0));

  // test source current, should start as 0 from Component default
  double current = 3.3;
  REQUIRE(compare_double(cs.get_current(), 0));
  cs.set_value(current);
  REQUIRE(compare_double(cs.get_current(), current));

  // construct with pointers, test current and voltage
  double v1 = 5.2, v2 = 1.3;
  node1ptr->set_voltage(v1);
  node2ptr->set_voltage(v2);
  CurrentSource cs2(node1ptr, node2ptr);
  REQUIRE(compare_double(cs2.get_current(), 0));
  cs2.set_value(-current);
  REQUIRE(compare_double(cs2.get_voltage(), v2 - v1));
  REQUIRE(compare_double(cs2.get_current(), -current));

  delete node1ptr;
  delete node2ptr;
}

// Resistor class unit tests
TEST_CASE("Network: Test Resistor", "[network]")
{
  // test inheritance
  Resistor r;

  REQUIRE(r.get_node_a() == nullptr);
  REQUIRE(r.get_node_b() == nullptr);
  REQUIRE_THROWS_AS(r.get_voltage(), std::logic_error);

  Node *node1ptr = new Node();
  Node *node2ptr = new Node();
  REQUIRE_NOTHROW(r.set_node_a(node1ptr));
  REQUIRE_NOTHROW(r.set_node_b(node2ptr));
  REQUIRE(r.get_node_a() == node1ptr);
  REQUIRE(r.get_node_b() == node2ptr);
  REQUIRE(compare_double(r.get_voltage(), 0));

  // test resistance, should start as 0 from Component default
  double resistance = 590;
  REQUIRE(compare_double(r.get_value(), 0));
  r.set_value(0); // 0 resistance is allowed
  r.set_value(resistance);
  REQUIRE(compare_double(r.get_value(), resistance));

  // test negative resistance
  REQUIRE_THROWS_AS(r.set_value(-resistance), std::invalid_argument);

  // test current
  double v1 = 5.2, v2 = 1.3;
  node1ptr->set_voltage(v1);
  node2ptr->set_voltage(v2);
  REQUIRE(compare_double(r.get_current(), (v2 - v1) / resistance));

  // test get_current throws
  r.set_node_a(nullptr);
  // node a nullptr
  REQUIRE_THROWS_AS(r.get_current(), std::logic_error);
  r.set_node_b(nullptr);
  // both nodes nullptr
  REQUIRE_THROWS_AS(r.get_current(), std::logic_error);
  r.set_node_a(node1ptr);
  // node b still nullptr
  REQUIRE_THROWS_AS(r.get_current(), std::logic_error);
  r.set_node_b(node2ptr);
  // valid
  REQUIRE(compare_double(r.get_current(), (v2 - v1) / resistance));
  // div by 0
  r.set_value(0);
  REQUIRE_THROWS_AS(r.get_current(), std::logic_error);

  delete node1ptr;
  delete node2ptr;
}

// General unit tests of overriding and dynamic binding
TEST_CASE("Network: Test overriding and dynamic binding", "[network]")
{
  Component c;
  Resistor r;
  Component *c_ptr = new Resistor();

  REQUIRE_NOTHROW(c.set_value(-1));
  REQUIRE_THROWS_AS(r.set_value(-1), std::invalid_argument);
  REQUIRE_THROWS_AS(c_ptr->set_value(-1), std::invalid_argument);

  c.set_value(0);
  r.set_value(0);
  c_ptr->set_value(0);
  REQUIRE_NOTHROW(c.get_current());
  REQUIRE_THROWS_AS(r.get_current(), std::logic_error);
  REQUIRE_THROWS_AS(c_ptr->get_current(), std::logic_error);

  double val = 0.1;
  Component c_base(val);
  VoltageSource vs(val);
  CurrentSource cs(val);
  Component *c_ptr1 = new VoltageSource(val);
  Component *c_ptr2 = new CurrentSource(val);

  REQUIRE(compare_double(c_base.get_current(), 0.0));
  REQUIRE(compare_double(vs.get_current(), 0.0));
  REQUIRE(compare_double(cs.get_current(), val));
  REQUIRE(compare_double(c_ptr1->get_current(), 0.0));
  REQUIRE(compare_double(c_ptr2->get_current(), val));

  REQUIRE_THROWS_AS(c_base.get_voltage(), std::logic_error);
  REQUIRE(compare_double(vs.get_voltage(), val));
  REQUIRE_THROWS_AS(cs.get_voltage(), std::logic_error);
  REQUIRE(compare_double(c_ptr1->get_voltage(), val));
  REQUIRE_THROWS_AS(c_ptr2->get_voltage(), std::logic_error);

  delete c_ptr;
  delete c_ptr1;
  delete c_ptr2;
}

// Write your own test cases here.

// Uncomment these partial test cases when you are ready to test the dividers.

TEST_CASE("Network: Test VoltageDivider", "[network]")
{
  double voltage = 5.0;
  const int num = 2;
  double threshold = 1e-9;
  double res[num] = {200, 400};
  VoltageDivider div(voltage, res, num);
  REQUIRE(div.get_source_voltage() == voltage);
  REQUIRE(div.get_num_resistors() == num);
  REQUIRE(div.get_num_components() == 3);

  REQUIRE(div.get_loop_current() == (voltage / 600));
  REQUIRE(div.get_node_voltage(0) == 0);
  REQUIRE(div.get_node_voltage(1) == voltage);
  REQUIRE(div.get_node_voltage(2) - (voltage * 4 / 6) <= threshold);
  REQUIRE_THROWS_AS(div.get_node_voltage(3), std::logic_error);
  REQUIRE(div.get_num_nodes() == 3);
  REQUIRE(div.get_resistance(0) == 200);
  REQUIRE(div.get_resistance(1) == 400);
  double res2[num] = {200, -400};
  REQUIRE_THROWS_AS(VoltageDivider(voltage, res2, num), std::invalid_argument);
}

TEST_CASE("Network: Test CurrentDivider", "[network]")
{
  double current = 0.006;
  const int num = 2;
  double res[num] = {15000, 75000};
  double threshold = 1e-9;
  CurrentDivider div(current, res, num);

  REQUIRE(div.get_source_current() == current);
  REQUIRE(div.get_num_resistors() == num);
  REQUIRE(div.get_num_components() == 3);

  REQUIRE(div.get_node_voltage(0) == 0);
  REQUIRE(div.get_node_voltage(1) - 75 <= threshold);
  REQUIRE_THROWS_AS(div.get_node_voltage(2), std::logic_error);
  REQUIRE(div.get_num_nodes() == 2);
  REQUIRE(div.get_resistance(0) == 15000);
  REQUIRE(div.get_resistance(1) == 75000);
  double res2[num] = {200, -400};
  REQUIRE_THROWS_AS(CurrentDivider(current, res2, num), std::invalid_argument);
}
TEST_CASE("Network: Test PracticalVsCircuit", "[network]")
{
  double r_load = 2000;
  double r_source = 1000;
  double source = 20;
  double threshold = 1e-9;
  PracticalVsCircuit pr(source, r_source, r_load);
  REQUIRE(r_load == pr.get_component_value(2));
  REQUIRE(2000 == pr.get_component_value(2));

  pr.set_load(3000);
  REQUIRE(pr.get_component_value(2) == 3000);

  REQUIRE(pr.maximum_power_transfer(3000) == false);
  REQUIRE(pr.maximum_power_transfer(1000));

  // dyanmic vs static

  VoltageDivider *pr2 = new PracticalVsCircuit(source, r_source, r_load);

  REQUIRE(pr2->get_source_voltage() - source - pr2->get_resistor_voltage(0) <= threshold);
  REQUIRE(pr2->VoltageDivider::get_source_voltage() - source <= threshold);

  Network *pr3 = new PracticalVsCircuit(source, r_source, r_load);

  REQUIRE(pr3->get_node_voltage(1) - source <= threshold);
  REQUIRE(pr3->get_node_voltage(2) - pow(source, 2) / (4 * r_source));

  delete pr3;
  delete pr2;

  // reference and pointer

  Resistor obj;
  obj.set_value(100);

  Component &ref = obj;
  Component *ptr = &obj;

  REQUIRE_THROWS_AS(ref.set_value(-1), std::invalid_argument);
  REQUIRE_THROWS_AS(ptr->set_value(-1), std::invalid_argument);

  REQUIRE(obj.get_value() - 100 <= threshold);
}

// Checkoff test_cases

TEST_CASE("Network: Test CurrentDivider checkoff", "[network]")
{
  double res1[3]{2000, 3000, 6000};
  double res2[4]{2000, 3000, 6000, 1000};
  int obj1_num_resistors = 3;
  int obj2_num_resistors = 4;
  CurrentDivider obj1(1, res1, obj1_num_resistors);
  CurrentDivider obj2(1, res2, obj2_num_resistors);
  REQUIRE(obj1.get_node_voltage(1) > obj2.get_node_voltage(1));

  for (int i = 1; i <= obj1_num_resistors; i++)
  {
    REQUIRE(obj1.get_component_current(i) > obj2.get_component_current(i));
  }
}

class PracticalIsCircuit : public CurrentDivider
{
private:
public:
  PracticalIsCircuit(double sc, double Rs, double load) : CurrentDivider(sc, std::vector<double>{Rs, load}.data(), 2)
  {
  }
  double get_load_current() const
  {
    return get_component_current(2);
  }
  void set_load(double rl)
  {
    set_resistance(1, rl);
  }
};

TEST_CASE("Checkoff 10 Task A: PracticalIsCircuit", "[checkoff]")
{

  PracticalIsCircuit pis(0.1, 1000, 3000);
  REQUIRE(std::abs(pis.get_load_current() - 0.025) < 1e-9); // 0.1 * 1k / (1k + 3k)
  pis.set_load(1000);
  REQUIRE(std::abs(pis.get_load_current() - 0.05) < 1e-9); // matched load: half the source current
  REQUIRE(std::abs(pis.get_resistance(1) - 1000) < 1e-9);
  REQUIRE_THROWS_AS(pis.set_load(-1), std::invalid_argument);
}
