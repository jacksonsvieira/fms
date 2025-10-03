
#include <iostream>
#include <string>
#include <sys/types.h>
#include <unordered_map>

enum State { ONLINE, OFFLINE, LOCKED, UNLOCKED };
enum Action { INIT, COIN, PUSH, ON, OFF, NOT_MAPPED };

class MachineState {
  State _current_state = OFFLINE;
  uint _total_of_coins = 0;

public:
  Action get_input_action(std::string input) {
    if (input == "COIN")
      return COIN;

    if (input == "PUSH")
      return PUSH;

    if (input == "ON")
      return ON;

    if (input == "OFF")
      return OFF;

    if (input == "INIT")
      return INIT;

    return NOT_MAPPED;
  }

  void change_state(std::string input) {
    auto cur_input_action = get_input_action(input);

    if (cur_input_action == COIN)
      _total_of_coins++;

    switch (_current_state) {
    case LOCKED:
      if (cur_input_action == COIN) {
        _current_state = UNLOCKED;
      }
      if (cur_input_action == OFF) {
        _current_state = OFFLINE;
      }
    case UNLOCKED:
      if (cur_input_action == PUSH) {
        _current_state = LOCKED;
      }
      if (cur_input_action == OFF) {
        _current_state = OFFLINE;
      }
    case OFFLINE:
      if (cur_input_action == ON) {
        _current_state = ONLINE;
      }
    case ONLINE:
      if (cur_input_action == OFF) {
        _current_state = OFFLINE;
      }

      if (cur_input_action == INIT) {
        _current_state = LOCKED;
      }
    }
  }

  void on() { _current_state = ONLINE; }

  void off() { _current_state = OFFLINE; }

  State get_current_state() { return _current_state; }

  int get_total_of_coins() { return _total_of_coins; }
};

std::pmr::unordered_map<State, std::string> display_state{
    {LOCKED, "LOCKED"},
    {UNLOCKED, "UNLOCKED"},
    {ONLINE, "ONLINE"},
    {OFFLINE, "OFFLINE"}};

std::string get_available_actions_for_state(State state) {
  switch (state) {
  case LOCKED:
    return "COIN;OFF";
  case UNLOCKED:
    return "PUSH;OFF";
  case OFFLINE:
    return "ON";
  case ONLINE:
    return "INIT;OFF";
  default:
    return "Unkown!";
  }
}

int main() {
  MachineState mt;
  mt.on();

  std::cout << "CURRENT STATE: " << display_state[mt.get_current_state()]
            << "\n";
  std::cout << "AVAILABLE OPTIONS: "
            << get_available_actions_for_state(mt.get_current_state())
            << "\n\n";

  std::string input;
  while (std::cin >> input) {
    mt.change_state(input);
    std::cout << "INPUT: " << input << "\n";
    std::cout << "CURRENT STATE: " << display_state[mt.get_current_state()]
              << "\n";

    if (mt.get_current_state() == OFFLINE) {
      break;
    }

    std::cout << "AVAILABLE OPTIONS: "
              << get_available_actions_for_state(mt.get_current_state())
              << "\n\n";
  }

  std::cout << "TOTAL OF COINS: " << mt.get_total_of_coins() << "\n";

  return 0;
}
