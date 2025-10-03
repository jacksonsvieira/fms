#include <iostream>
#include <string>
#include <sys/types.h>
#include <unordered_map>

enum class State { INITIAL, STRING, CODE, COMMENT, BLOCK_COMMENT };

// int main = 0; // heljfkdsljfdlskj
// int main = 0; /* fdksljfdslkfjds
//
// int main = "// hello"

enum class Action {
  DOUBLE_QUOTES,
  CODE,
  BLOCK_COMMENT,
  INLINE_COMMENT,
  NOT_MAPPED,
  BLANK
};

class MachineState {
  State _current_state = State::INITIAL;

  std::pmr::unordered_map<State, std::string> display_state{
      {State::INITIAL, "INITIAL"},
      {State::STRING, "STRING"},
      {State::CODE, "CODE"},
      {State::COMMENT, "COMMENT"},
      {State::BLOCK_COMMENT, "BLOCK COMMENT"}};

public:
  // receive a pointer to a character and then len of the line;
  Action get_input_action(char *c, int length) {
    std::cout << "c: " << *c << "\n";
    if (*c == '"')
      return Action::DOUBLE_QUOTES;
    if (*c == '/')
      return Action::INLINE_COMMENT;
    if (*c == '\0')
      return Action::BLANK;
    return Action::CODE;
  }

  // receive a line
  void change_state(std::string &input) {
    int size = input.size();

    // how to change the left and rigth for exaple if is a inline comment should
    // avance with the pointer left + 2

    int left = 0;
    int rigth = input.size();

    int total_code_ocurrences = 0;
    int total_block_comments_ocurrences = 0;
    int total_comments_ocurrences = 0;
    int total_blank_ocurrences = 0;

    while (left < rigth) {
      std::cout << "CURRENT STATE: " << display_state[get_current_state()]
                << "\n";

      auto action = get_input_action(&input[left], size);

      switch (_current_state) {
      case State::STRING:
        if (action == Action::DOUBLE_QUOTES) {
          _current_state = State::INITIAL;
        }
        break;
      case State::BLOCK_COMMENT:
        if (action == Action::BLOCK_COMMENT) {
          _current_state = State::INITIAL;
        }
        break;
      case State::COMMENT:
        break;
      case State::CODE:
        if (action == Action::INLINE_COMMENT) {
          _current_state = State::COMMENT;
        }

        if (action == Action::DOUBLE_QUOTES) {
          _current_state = State::STRING;
        }

        if (action == Action::BLOCK_COMMENT) {
          _current_state = State::BLOCK_COMMENT;
        }

        break;
      case State::INITIAL:
        if (action == Action::INLINE_COMMENT) {
          _current_state = State::COMMENT;
        }

        if (action == Action::CODE) {
          _current_state = State::CODE;
        }

        if (action == Action::BLANK) {
          _current_state = State::INITIAL;
        }

        break;
      }

      // if a inline commnet and its in the end reset to INITIAL because in the
      // next line should start on INITIAL state

      // if the current_state is a inline block and its the end of line should
      // update the totals of ocurrences of block_comments++

      // if the current state is a code and its in the end of line should update
      // the total of code lines to++ and next line should start o INITIAL state

      // TODO: In my option the ";" is more important because identifier a
      // ocorrencia of a block of code, for example a code that write in a
      // single line can have multiples code block, if a the number of code
      // block is heigher than number of lines; maybe the code has not formated
      // as expected or is a code of a "leetcoder";

      // TODO: Count the cognitive complexity

      // IDEIA: fun code analyser integrate with IA. for example give a source
      // make a prompt to joke with the analytics for example if the code have
      // more comments like that code lines, make a joke about this, for example
      // is not good practice, ...

      left++;
    }
  }

  State get_current_state() { return _current_state; }
};

int main() {
  MachineState mt;
  std::string line = "int count = 0;// count";
  mt.change_state(line);
  return 0;
}
