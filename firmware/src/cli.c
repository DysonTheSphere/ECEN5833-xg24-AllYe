#include <string.h>
#include <stdio.h>
#include "cli.h"
#include "sl_assert.h"
#include "sl_cli.h"
#include "sl_cli_instances.h"
#include "sl_cli_arguments.h"
#include "sl_cli_handles.h"

void echo_str(sl_cli_command_arg_t *arguments);
void echo_int(sl_cli_command_arg_t *arguments);

static const sl_cli_command_info_t cmd__echostr =
  SL_CLI_COMMAND(echo_str,
                 "echoes string arguments to the output",
                 "Just a string...",
                 { SL_CLI_ARG_WILDCARD, SL_CLI_ARG_END, });

static const sl_cli_command_info_t cmd__echoint =
  SL_CLI_COMMAND(echo_int,
                 "echoes integer arguments to the output",
                 "Just a number...",
                 { SL_CLI_ARG_INT8, SL_CLI_ARG_ADDITIONAL, SL_CLI_ARG_END, });

static sl_cli_command_entry_t a_table[] = {
  { "echo_str", &cmd__echostr, false },
  { "echo_int", &cmd__echoint, false },
  { NULL, NULL, false },
};

static sl_cli_command_group_t a_group = {
  { NULL },
  false,
  a_table
};

sl_cli_command_group_t *command_group = &a_group;

void echo_str(sl_cli_command_arg_t *arguments)
{
  printf("<<echo_str command>>\r\n");
  for (int i = 0; i < sl_cli_get_argument_count(arguments); i++) {
    printf("%s\r\n", sl_cli_get_argument_string(arguments, i));
  }
}

void echo_int(sl_cli_command_arg_t *arguments)
{
  printf("<<echo_int command>>\r\n");
  for (int i = 0; i < sl_cli_get_argument_count(arguments); i++) {
    printf("%i\r\n", sl_cli_get_argument_int8(arguments, i));
  }
}

void cli_app_init(void)
{
  bool status = sl_cli_command_add_command_group(sl_cli_inst_handle, command_group);
  EFM_ASSERT(status);
}
