#include "attendance.h"

#include <stdio.h>
#include <string.h>

static void print_help(void)
{
    printf("\nCommands:\n");
    printf("  mark <student_id> <PRESENT|ABSENT|LATE>  Record attendance\n");
    printf("  view                                   Show all records\n");
    printf("  validate                               Verify blockchain integrity\n");
    printf("  tamper <block_index>                   Demo tamper detection\n");
    printf("  help                                   Show this help message\n");
    printf("  quit                                   Exit the program\n\n");
}

static void trim_input(char *input)
{
    size_t len = strlen(input);
    while (len > 0 && (input[len - 1] == '\n' || input[len - 1] == '\r' || input[len - 1] == ' ')) {
        input[len - 1] = '\0';
        len--;
    }
}

int main(void)
{
    StudentRegistry registry;
    Blockchain chain;
    char line[256];
    char command[32];
    char arg1[STUDENT_ID_LEN];
    char arg2[STATUS_LEN];
    int tamper_index;

    printf("Blockchain Attendance Tracking System\n");
    printf("=====================================\n");

    if (!load_student_registry(&registry, STUDENTS_FILE)) {
        return 1;
    }

    if (!crypto_init_keys()) {
        crypto_cleanup();
        return 1;
    }

    if (!blockchain_load(&chain, CHAIN_FILE)) {
        if (!blockchain_init(&chain)) {
            crypto_cleanup();
            return 1;
        }
        if (!blockchain_save(&chain, CHAIN_FILE)) {
            crypto_cleanup();
            return 1;
        }
    }

    print_help();

    while (1) {
        printf("attendance> ");
        if (fgets(line, sizeof(line), stdin) == NULL) {
            break;
        }

        trim_input(line);
        if (line[0] == '\0') {
            continue;
        }

        if (sscanf(line, "%31s", command) != 1) {
            continue;
        }

        if (strcmp(command, "quit") == 0 || strcmp(command, "exit") == 0) {
            break;
        } else if (strcmp(command, "help") == 0) {
            print_help();
        } else if (strcmp(command, "view") == 0) {
            blockchain_print_records(&chain);
        } else if (strcmp(command, "validate") == 0) {
            if (!blockchain_validate(&chain)) {
                printf("Chain validation FAILED.\n");
            }
        } else if (strcmp(command, "mark") == 0) {
            if (sscanf(line, "%31s %19s %9s", command, arg1, arg2) != 3) {
                printf("Usage: mark <student_id> <PRESENT|ABSENT|LATE>\n");
                continue;
            }
            if (!blockchain_add_attendance(&chain, &registry, arg1, arg2)) {
                /* Error already printed */
            }
        } else if (strcmp(command, "tamper") == 0) {
            if (sscanf(line, "%31s %d", command, &tamper_index) != 2) {
                printf("Usage: tamper <block_index>\n");
                continue;
            }
            blockchain_tamper_demo(&chain, tamper_index);
        } else {
            printf("Unknown command: %s (type 'help' for options)\n", command);
        }
    }

    crypto_cleanup();
    printf("Goodbye.\n");
    return 0;
}
