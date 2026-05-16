#ifndef ATTENDANCE_H
#define ATTENDANCE_H

#include <stdbool.h>
#include <stddef.h>
#include <time.h>

#define MAX_STUDENTS 256
#define MAX_BLOCKS 4096
#define STUDENT_ID_LEN 20
#define FULL_NAME_LEN 50
#define COURSE_CODE_LEN 10
#define STATUS_LEN 10
#define HASH_LEN 65
#define SIGNATURE_LEN 72
#define GENESIS_PREV_HASH "0000000000000000000000000000000000000000000000000000000000000000"

#define STUDENTS_FILE "students.txt"
#define CHAIN_FILE "attendance_chain.dat"
#define PRIVATE_KEY_FILE "attendance_private.pem"
#define PUBLIC_KEY_FILE "attendance_public.pem"

typedef struct {
    char student_id[STUDENT_ID_LEN];
    char full_name[FULL_NAME_LEN];
    char course_code[COURSE_CODE_LEN];
} Student;

typedef struct {
    int index;
    time_t timestamp;
    char student_id[STUDENT_ID_LEN];
    char full_name[FULL_NAME_LEN];
    char course_code[COURSE_CODE_LEN];
    char status[STATUS_LEN];
    char previous_hash[HASH_LEN];
    unsigned char signature[SIGNATURE_LEN];
    char hash[HASH_LEN];
} Block;

typedef struct {
    Student students[MAX_STUDENTS];
    size_t count;
} StudentRegistry;

typedef struct {
    Block blocks[MAX_BLOCKS];
    size_t length;
} Blockchain;

/* students.c */
bool load_student_registry(StudentRegistry *registry, const char *path);
const Student *find_student(const StudentRegistry *registry, const char *student_id);
bool is_valid_status(const char *status);

/* crypto.c */
bool crypto_init_keys(void);
void crypto_cleanup(void);
bool compute_block_hash(const Block *block, char *out_hash);
bool sign_block(Block *block);
bool verify_block_signature(const Block *block);
size_t signature_length(const unsigned char *signature, size_t max_len);

/* blockchain.c */
bool blockchain_init(Blockchain *chain);
bool blockchain_load(Blockchain *chain, const char *path);
bool blockchain_save(const Blockchain *chain, const char *path);
bool blockchain_add_attendance(Blockchain *chain, const StudentRegistry *registry,
                               const char *student_id, const char *status);
bool blockchain_validate(const Blockchain *chain);
void blockchain_print_records(const Blockchain *chain);
bool blockchain_tamper_demo(Blockchain *chain, int block_index);

#endif /* ATTENDANCE_H */
