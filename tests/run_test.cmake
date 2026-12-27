# Runs a word count program and compares its stdout with the expected file.
# Usage: cmake -DPROGRAM=<exe> -DINPUT=<file> -DEXPECTED=<file> -P run_test.cmake

execute_process(
  COMMAND "${PROGRAM}" "${INPUT}"
  OUTPUT_VARIABLE actual
  RESULT_VARIABLE exit_code
)

if(NOT exit_code EQUAL 0)
  message(FATAL_ERROR "Program failed with exit code: ${exit_code}")
endif()

file(READ "${EXPECTED}" expected)

if(NOT actual STREQUAL expected)
  message(FATAL_ERROR "Output differs from ${EXPECTED}\n--- actual ---\n${actual}")
endif()

