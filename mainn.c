/* ============================================================================
 *  SHARED SETUP: Headers, Constants, Data Structures, and Function Prototypes
 *  (Brief overview before Member 1 begins)
 * ============================================================================ */

#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_LENGTH      100
#define GUESSES_PER_SEC 1e10   // Assumed offline GPU attack: 10 billion guesses/sec

// Represents a password policy for the comparison table (Member 3)
typedef struct {
    const char *name;
    int length;
    int charsetSize;
} PasswordPolicy;

// Member 1 Prototypes: Input Handling & Character-Set Detection
void clearInputBuffer(void);
int  readValidPassword(char password[], size_t bufSize);
int  detectCharacterSet(const char password[]);

// Member 2 Prototypes: Mathematical Search Space, Entropy & Crack-Time Engine
double      calculateSearchSpace(int charsetSize, int length);
double      calculateEntropy(int charsetSize, int length);
const char *getStrengthLabel(double entropy);
void        formatCrackTime(double searchSpace, char *buffer, size_t bufSize);

// Member 3 Prototypes: Reporting, Policy Comparison Table & Menu Controller
void displayResults(const char password[], int charsetSize);
void displayPolicyComparison(void);


/* ============================================================================
 *  MEMBER 1: INPUT SAFETY & CHARACTER-SET DETECTION
 *  Responsibilities:
 *    1. Safely read and validate user input without buffer-overflow bugs.
 *    2. Reject unsupported (non-ASCII / control) bytes so length stays accurate.
 *    3. Identify active character classes to determine total charset size (N).
 * ============================================================================ */

// Flushes leftover characters from stdin up to the next newline or EOF
void clearInputBuffer(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF);
}

// Reads a password safely; returns 1 on valid input, 0 on EOF/exit
int readValidPassword(char password[], size_t bufSize) {
    while (1) {
        printf("\nEnter a password to analyze: ");

        if (fgets(password, (int)bufSize, stdin) == NULL)
            return 0;

        size_t length = strlen(password);

        // Strip trailing newline (and '\r' on Windows CRLF input)
        if (length > 0 && password[length - 1] == '\n') {
            password[--length] = '\0';
            if (length > 0 && password[length - 1] == '\r')
                password[--length] = '\0';
        } else if (!feof(stdin)) {
            // Input exceeded buffer before hitting newline; discard the rest
            clearInputBuffer();
            printf("Password is too long. Maximum length is %d.\n", MAX_LENGTH);
            continue;
        }

        if (length > MAX_LENGTH) {
            printf("Password is too long. Maximum length is %d.\n", MAX_LENGTH);
            continue;
        }

        if (length == 0) {
            printf("Password cannot be empty!\n");
            continue;
        }

        return 1;
    }
}

// Scans password characters and returns effective charset size (N), or -1 if invalid
int detectCharacterSet(const char password[]) {
    int lowercase = 0, uppercase = 0;
    int digits = 0, special = 0, spaces = 0;

    for (int i = 0; password[i] != '\0'; i++) {
        unsigned char ch = (unsigned char)password[i];

        // Allow only standard printable ASCII (32 to 126)
        if (ch < 32 || ch > 126)
            return -1;

        if (islower(ch))
            lowercase = 1;
        else if (isupper(ch))
            uppercase = 1;
        else if (isdigit(ch))
            digits = 1;
        else if (ch == ' ')
            spaces = 1;
        else if (ispunct(ch))
            special = 1;
    }

    printf("\n--- CHARACTER ANALYSIS ---\n");
    printf("Lowercase letters:  %s\n", lowercase ? "Yes" : "No");
    printf("Uppercase letters:  %s\n", uppercase ? "Yes" : "No");
    printf("Numbers:            %s\n", digits ? "Yes" : "No");
    printf("Special characters: %s\n", special ? "Yes" : "No");
    printf("Spaces:             %s\n", spaces ? "Yes" : "No");

    // Sum pool sizes: 26 + 26 + 10 + 32 + 1 = 95 max printable ASCII chars
    int size = 0;
    if (lowercase) size += 26;
    if (uppercase) size += 26;
    if (digits)    size += 10;
    if (special)   size += 32;
    if (spaces)    size += 1;

    return size;
}


/* ============================================================================
 *  MEMBER 2: MATHEMATICAL ENGINE (SEARCH SPACE, ENTROPY & CRACK TIME)
 *  Responsibilities:
 *    1. Compute theoretical brute-force search space: N^L.
 *    2. Compute password entropy in bits: L * log2(N).
 *    3. Classify password strength and translate combinations into crack times.
 * ============================================================================ */

// Total possible combinations for charset size N and length L: N^L
// Uses double (max ~1.8e308), which safely holds 95^100 (~5.9e197) across OSes
double calculateSearchSpace(int charsetSize, int length) {
    return pow((double)charsetSize, (double)length);
}

// Theoretical entropy in bits assuming uniform random character selection
double calculateEntropy(int charsetSize, int length) {
    return (double)length * log2((double)charsetSize);
}

// Maps bit entropy to standard qualitative strength tiers
const char *getStrengthLabel(double entropy) {
    if (entropy < 28.0)
        return "Very Weak";
    else if (entropy < 36.0)
        return "Weak";
    else if (entropy < 60.0)
        return "Moderate";
    else if (entropy < 80.0)
        return "Strong";
    else
        return "Very Strong";
}

// Converts average brute-force time (50% of search space) into readable units
void formatCrackTime(double searchSpace, char *buffer, size_t bufSize) {
    if (isnan(searchSpace) || isinf(searchSpace)) {
        snprintf(buffer, bufSize, "Inf yrs");
        return;
    }

    // On average, an attacker finds the password halfway through the search space
    double seconds = (searchSpace / 2.0) / GUESSES_PER_SEC;

    if (seconds < 0.001) {
        snprintf(buffer, bufSize, "< 1 ms");
    } else if (seconds < 1.0) {
        snprintf(buffer, bufSize, "%.1f ms", seconds * 1000.0);
    } else if (seconds < 60.0) {
        snprintf(buffer, bufSize, "%.1f sec", seconds);
    } else if (seconds < 3600.0) {
        snprintf(buffer, bufSize, "%.1f min", seconds / 60.0);
    } else if (seconds < 86400.0) {
        snprintf(buffer, bufSize, "%.1f hrs", seconds / 3600.0);
    } else if (seconds < 31557600.0) {
        snprintf(buffer, bufSize, "%.1f days", seconds / 86400.0);
    } else {
        double years = seconds / 31557600.0;
        if (years < 1e3)
            snprintf(buffer, bufSize, "%.1f yrs", years);
        else if (years < 1e6)
            snprintf(buffer, bufSize, "%.1fK yrs", years / 1e3);
        else if (years < 1e9)
            snprintf(buffer, bufSize, "%.1fM yrs", years / 1e6);
        else if (years < 1e12)
            snprintf(buffer, bufSize, "%.1fB yrs", years / 1e9);
        else
            snprintf(buffer, bufSize, "%.2e yr", years);
    }
}


/* ============================================================================
 *  MEMBER 3: REPORTING, POLICY COMPARISON TABLE & MAIN MENU CONTROLLER
 *  Responsibilities:
 *    1. Present the single-password analysis report clearly.
 *    2. Generate the side-by-side policy table comparing common guidance.
 *    3. Coordinate the interactive main menu linking all three modules.
 * ============================================================================ */

// Displays full analysis report for one user-entered password
void displayResults(const char password[], int charsetSize) {
    int length = (int)strlen(password);
    double searchSpace = calculateSearchSpace(charsetSize, length);
    double entropy = calculateEntropy(charsetSize, length);
    char crackTime[32];

    formatCrackTime(searchSpace, crackTime, sizeof(crackTime));

    printf("\n====================================\n");
    printf("       PASSWORD ANALYSIS REPORT\n");
    printf("====================================\n");
    printf("Password Length:    %d\n", length);
    printf("Character Set Size: %d\n", charsetSize);
    printf("Search Space:       %.5e\n", searchSpace);
    printf("Estimated Entropy:  %.2f bits\n", entropy);
    printf("Avg Brute-Force*:   %s\n", crackTime);
    printf("\n--- PASSWORD STRENGTH ---\n");
    printf("Strength:           %s\n", getStrengthLabel(entropy));
    printf("\n*Assumes random selection at 10B guesses/sec.\n");
    printf("====================================\n");
}

// Displays full comparison table across common password policies & guidance
void displayPolicyComparison(void) {
    PasswordPolicy policies[] = {
        {"4-digit Numeric PIN",     4,  10},
        {"8-char Lowercase Only",   8,  26},
        {"8-char Complex (Legacy)", 8,  94},
        {"10-char Alphanumeric",    10, 62},
        {"12-char Lowercase Only",  12, 26},
        {"16-char Lower + Space",   16, 27},
        {"12-char Mixed",           12, 94},
        {"16-char Mixed (Modern)",  16, 94}
    };

    size_t count = sizeof(policies) / sizeof(policies[0]);

    printf("\n======================================================================================\n");
    printf("               PASSWORD POLICY COMPARISON VS. COMMON GUIDANCE\n");
    printf("======================================================================================\n");
    printf("%-23s | %3s | %3s | %10s | %6s | %-13s | %-11s\n",
           "Policy", "Len", "Set", "Space", "Bits", "Avg Crack*", "Strength");
    printf("------------------------+-----+-----+------------+--------+---------------+------------\n");

    for (size_t i = 0; i < count; i++) {
        double space = calculateSearchSpace(policies[i].charsetSize, policies[i].length);
        double entropy = calculateEntropy(policies[i].charsetSize, policies[i].length);
        char crackTime[32];
        formatCrackTime(space, crackTime, sizeof(crackTime));

        printf("%-23s | %3d | %3d | %10.2e | %6.2f | %-13s | %-11s\n",
               policies[i].name,
               policies[i].length,
               policies[i].charsetSize,
               space,
               entropy,
               crackTime,
               getStrengthLabel(entropy));
    }

    // Quantify why length outperforms legacy short-complex rules
    double legacySpace  = calculateSearchSpace(94, 8);
    double lower12Space = calculateSearchSpace(26, 12);
    double ratio        = lower12Space / legacySpace;

    printf("======================================================================================\n");
    printf("*Avg Crack assumes uniform random selection at 10 billion guesses/sec.\n\n");
    printf("--- KEY TAKEAWAYS VS. COMMON GUIDANCE ---\n");
    printf("1. Length beats complexity: A 12-char lowercase password has a %.1fx larger search\n", ratio);
    printf("   space than a legacy 8-char complex password (94^8).\n");
    printf("2. Why modern standards (e.g., NIST SP 800-63B) emphasize length over forced symbols:\n");
    printf("   Length grows search space exponentially, whereas mandatory symbols often push\n");
    printf("   humans toward predictable patterns (e.g., 'Password1!').\n");
    printf("3. Theoretical vs. real space: Formulas assume randomness; dictionary words and\n");
    printf("   common substitutions drastically reduce real-world cracking time.\n");
}

// Main program loop coordinating all three modules
int main(void) {
    char menuBuf[16];
    char password[MAX_LENGTH + 3]; // Room for MAX_LENGTH + '\r' + '\n' + '\0'
    int menuChoice = 0;

    printf("====================================\n");
    printf("    PASSWORD SPACE SEARCH ANALYZER\n");
    printf("====================================\n");

    while (1) {
        printf("\n--- MAIN MENU ---\n");
        printf("1. Analyze a custom password\n");
        printf("2. Compare password policies & common guidance\n");
        printf("3. Exit\n");
        printf("Select an option (1-3): ");

        if (fgets(menuBuf, sizeof(menuBuf), stdin) == NULL)
            break;

        if (strchr(menuBuf, '\n') == NULL)
            clearInputBuffer();

        if (sscanf(menuBuf, "%d", &menuChoice) != 1) {
            printf("Invalid input. Please enter 1, 2, or 3.\n");
            continue;
        }

        if (menuChoice == 1) {
            if (!readValidPassword(password, sizeof(password)))
                break;

            int charsetSize = detectCharacterSet(password);
            if (charsetSize <= 0) {
                printf("Unsupported characters detected. Use printable ASCII only.\n");
                continue;
            }

            displayResults(password, charsetSize);
        } else if (menuChoice == 2) {
            displayPolicyComparison();
        } else if (menuChoice == 3) {
            break;
        } else {
            printf("Please choose a valid option (1-3).\n");
        }
    }

    printf("\nThank you for using Password Space Search Analyzer!\n");
    return 0;
}

