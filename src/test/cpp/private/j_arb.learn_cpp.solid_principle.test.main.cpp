#include <catch2/catch_session.hpp>

int main(int arg_c, char** arg_v) {
  Catch::Session session;

  const int return_code =
      session.applyCommandLine(arg_c, arg_v);

  if (return_code != 0) {
    return return_code;
  }

  return session.run();
}