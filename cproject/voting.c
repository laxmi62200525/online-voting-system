#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_VOTERS 100
#define MAX_CANDIDATES 20

/* =========================================================
   STRUCTURES
   ========================================================= */

struct Voter
{
    int voterID;
    char name[50];
    int age;
    char gender[20];
    char phone[20];
    char email[60];
    char address[150];
    char password[30];
    int hasVoted;
};

struct Candidate
{
    int candidateID;
    char name[50];
    int age;
    char gender[20];
    char partyName[50];
    char partySymbol[20];
    char constituency[50];
    char qualification[80];
    char experience[80];
    char contact[20];
    char description[200];
    int votes;
};

/* =========================================================
   GLOBAL VARIABLES
   ========================================================= */

struct Voter voters[MAX_VOTERS];
struct Candidate candidates[MAX_CANDIDATES];

int voterCount = 0;
int candidateCount = 0;
int electionStarted = 0;

/* =========================================================
   FUNCTION DECLARATIONS
   ========================================================= */

void saveVoters();
void loadVoters();

void saveCandidates();
void loadCandidates();

void adminLogin();
void voterRegistration();
void voterLogin();

void addCandidate();
void displayCandidates();
void viewVoters();

void castVote(int voterIndex);

void displayResults();
void startElection();
void stopElection();

int findVoter(int voterID);
int findCandidate(int candidateID);

void clearInputBuffer();

/* =========================================================
   MAIN
   ========================================================= */

int main()
{
    int choice;

    loadVoters();
    loadCandidates();

    while (1)
    {
        printf("\n\n========================================\n");
        printf("          ONLINE VOTING SYSTEM\n");
        printf("========================================\n");

        printf("1. Admin Login\n");
        printf("2. Voter Registration\n");
        printf("3. Voter Login\n");
        printf("4. View Candidates\n");
        printf("5. View Results\n");
        printf("6. Exit\n");

        printf("\nElection Status: ");

        if (electionStarted)
            printf("OPEN\n");
        else
            printf("CLOSED\n");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                adminLogin();
                break;

            case 2:
                voterRegistration();
                break;

            case 3:
                voterLogin();
                break;

            case 4:
                displayCandidates();
                break;

            case 5:
                displayResults();
                break;

            case 6:
                printf("\nThank you for using the Online Voting System.\n");
                exit(0);

            default:
                printf("\nInvalid choice! Please try again.\n");
        }
    }

    return 0;
}

/* =========================================================
   ADMIN LOGIN
   ========================================================= */

void adminLogin()
{
    char username[30];
    char password[30];
    int choice;

    printf("\n========================================\n");
    printf("              ADMIN LOGIN\n");
    printf("========================================\n");

    printf("Username: ");
    scanf("%29s", username);

    printf("Password: ");
    scanf("%29s", password);

    /*
       Demo admin credentials
       Username: admin
       Password: admin123
    */

    if (strcmp(username, "admin") == 0 &&
        strcmp(password, "admin123") == 0)
    {
        printf("\nAdmin login successful!\n");

        while (1)
        {
            printf("\n========================================\n");
            printf("              ADMIN MENU\n");
            printf("========================================\n");

            printf("1. Add Candidate\n");
            printf("2. View Candidates\n");
            printf("3. Start Election\n");
            printf("4. Stop Election\n");
            printf("5. View Results\n");
            printf("6. View Registered Voters\n");
            printf("7. Logout\n");

            printf("\nEnter choice: ");
            scanf("%d", &choice);

            switch (choice)
            {
                case 1:
                    addCandidate();
                    break;

                case 2:
                    displayCandidates();
                    break;

                case 3:
                    startElection();
                    break;

                case 4:
                    stopElection();
                    break;

                case 5:
                    displayResults();
                    break;

                case 6:
                    viewVoters();
                    break;

                case 7:
                    printf("\nAdmin logged out successfully.\n");
                    return;

                default:
                    printf("\nInvalid choice!\n");
            }
        }
    }
    else
    {
        printf("\nInvalid username or password!\n");
    }
}

/* =========================================================
   VOTER REGISTRATION
   ========================================================= */

void voterRegistration()
{
    struct Voter v;

    if (voterCount >= MAX_VOTERS)
    {
        printf("\nVoter limit reached!\n");
        return;
    }

    printf("\n========================================\n");
    printf("           VOTER REGISTRATION\n");
    printf("========================================\n");

    printf("Enter Voter ID: ");
    scanf("%d", &v.voterID);

    if (findVoter(v.voterID) != -1)
    {
        printf("\nVoter ID already exists!\n");
        return;
    }

    clearInputBuffer();

    printf("Enter Full Name: ");
    fgets(v.name, sizeof(v.name), stdin);
    v.name[strcspn(v.name, "\n")] = '\0';

    printf("Enter Age: ");
    scanf("%d", &v.age);

    if (v.age < 18)
    {
        printf("\nYou must be 18 or above to vote.\n");
        return;
    }

    clearInputBuffer();

    printf("Enter Gender: ");
    fgets(v.gender, sizeof(v.gender), stdin);
    v.gender[strcspn(v.gender, "\n")] = '\0';

    printf("Enter Phone Number: ");
    fgets(v.phone, sizeof(v.phone), stdin);
    v.phone[strcspn(v.phone, "\n")] = '\0';

    printf("Enter Email: ");
    fgets(v.email, sizeof(v.email), stdin);
    v.email[strcspn(v.email, "\n")] = '\0';

    printf("Enter Address: ");
    fgets(v.address, sizeof(v.address), stdin);
    v.address[strcspn(v.address, "\n")] = '\0';

    printf("Create Password: ");
    fgets(v.password, sizeof(v.password), stdin);
    v.password[strcspn(v.password, "\n")] = '\0';

    v.hasVoted = 0;

    voters[voterCount] = v;
    voterCount++;

    saveVoters();

    printf("\n========================================\n");
    printf("       REGISTRATION SUCCESSFUL!\n");
    printf("========================================\n");

    printf("Voter ID : %d\n", v.voterID);
    printf("Name     : %s\n", v.name);
}

/* =========================================================
   VOTER LOGIN
   ========================================================= */

void voterLogin()
{
    int voterID;
    char password[30];

    printf("\n========================================\n");
    printf("              VOTER LOGIN\n");
    printf("========================================\n");

    printf("Enter Voter ID: ");
    scanf("%d", &voterID);

    int index = findVoter(voterID);

    if (index == -1)
    {
        printf("\nVoter not found!\n");
        return;
    }

    printf("Enter Password: ");
    scanf("%29s", password);

    if (strcmp(voters[index].password, password) != 0)
    {
        printf("\nIncorrect password!\n");
        return;
    }

    printf("\nLogin successful!\n");
    printf("Welcome, %s!\n", voters[index].name);

    int choice;

    while (1)
    {
        printf("\n========================================\n");
        printf("              VOTER MENU\n");
        printf("========================================\n");

        printf("1. View Candidates\n");
        printf("2. Cast Vote\n");
        printf("3. Check Voting Status\n");
        printf("4. Logout\n");

        printf("\nEnter choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                displayCandidates();
                break;

            case 2:
                castVote(index);
                break;

            case 3:

                if (voters[index].hasVoted)
                    printf("\nYou have already voted.\n");
                else
                    printf("\nYou have not voted yet.\n");

                break;

            case 4:
                printf("\nLogged out successfully.\n");
                return;

            default:
                printf("\nInvalid choice!\n");
        }
    }
}

/* =========================================================
   ADD CANDIDATE
   ========================================================= */

void addCandidate()
{
    struct Candidate c;

    if (candidateCount >= MAX_CANDIDATES)
    {
        printf("\nCandidate limit reached!\n");
        return;
    }

    printf("\n========================================\n");
    printf("              ADD CANDIDATE\n");
    printf("========================================\n");

    printf("Enter Candidate ID: ");
    scanf("%d", &c.candidateID);

    if (findCandidate(c.candidateID) != -1)
    {
        printf("\nCandidate ID already exists!\n");
        return;
    }

    clearInputBuffer();

    printf("Enter Candidate Name: ");
    fgets(c.name, sizeof(c.name), stdin);
    c.name[strcspn(c.name, "\n")] = '\0';

    printf("Enter Age: ");
    scanf("%d", &c.age);

    if (c.age < 18)
    {
        printf("\nCandidate age must be at least 18.\n");
        return;
    }

    clearInputBuffer();

    printf("Enter Gender: ");
    fgets(c.gender, sizeof(c.gender), stdin);
    c.gender[strcspn(c.gender, "\n")] = '\0';

    printf("Enter Party Name: ");
    fgets(c.partyName, sizeof(c.partyName), stdin);
    c.partyName[strcspn(c.partyName, "\n")] = '\0';

    printf("Enter Party Symbol: ");
    fgets(c.partySymbol, sizeof(c.partySymbol), stdin);
    c.partySymbol[strcspn(c.partySymbol, "\n")] = '\0';

    printf("Enter Constituency: ");
    fgets(c.constituency, sizeof(c.constituency), stdin);
    c.constituency[strcspn(c.constituency, "\n")] = '\0';

    printf("Enter Qualification: ");
    fgets(c.qualification, sizeof(c.qualification), stdin);
    c.qualification[strcspn(c.qualification, "\n")] = '\0';

    printf("Enter Experience: ");
    fgets(c.experience, sizeof(c.experience), stdin);
    c.experience[strcspn(c.experience, "\n")] = '\0';

    printf("Enter Contact Number: ");
    fgets(c.contact, sizeof(c.contact), stdin);
    c.contact[strcspn(c.contact, "\n")] = '\0';

    printf("Enter Candidate Description: ");
    fgets(c.description, sizeof(c.description), stdin);
    c.description[strcspn(c.description, "\n")] = '\0';

    c.votes = 0;

    candidates[candidateCount] = c;
    candidateCount++;

    saveCandidates();

    printf("\n========================================\n");
    printf("       CANDIDATE ADDED SUCCESSFULLY!\n");
    printf("========================================\n");
}

/* =========================================================
   DISPLAY CANDIDATES
   ========================================================= */

void displayCandidates()
{
    if (candidateCount == 0)
    {
        printf("\nNo candidates available.\n");
        return;
    }

    printf("\n\n========================================\n");
    printf("          ELECTION CANDIDATES\n");
    printf("========================================\n");

    for (int i = 0; i < candidateCount; i++)
    {
        printf("\n----------------------------------------\n");

        printf("Candidate ID     : %d\n",
               candidates[i].candidateID);

        printf("Name             : %s\n",
               candidates[i].name);

        printf("Age              : %d\n",
               candidates[i].age);

        printf("Gender           : %s\n",
               candidates[i].gender);

        printf("Party Name       : %s\n",
               candidates[i].partyName);

        printf("Party Symbol     : %s\n",
               candidates[i].partySymbol);

        printf("Constituency     : %s\n",
               candidates[i].constituency);

        printf("Qualification    : %s\n",
               candidates[i].qualification);

        printf("Experience       : %s\n",
               candidates[i].experience);

        printf("Contact          : %s\n",
               candidates[i].contact);

        printf("Description      : %s\n",
               candidates[i].description);

        printf("Votes            : %d\n",
               candidates[i].votes);

        printf("----------------------------------------\n");
    }
}

/* =========================================================
   VIEW REGISTERED VOTERS
   ========================================================= */

void viewVoters()
{
    if (voterCount == 0)
    {
        printf("\nNo voters registered yet.\n");
        return;
    }

    printf("\n\n========================================\n");
    printf("          REGISTERED VOTERS\n");
    printf("========================================\n");

    for (int i = 0; i < voterCount; i++)
    {
        printf("\n----------------------------------------\n");

        printf("Voter ID       : %d\n",
               voters[i].voterID);

        printf("Name           : %s\n",
               voters[i].name);

        printf("Age            : %d\n",
               voters[i].age);

        printf("Gender         : %s\n",
               voters[i].gender);

        printf("Phone          : %s\n",
               voters[i].phone);

        printf("Email          : %s\n",
               voters[i].email);

        printf("Address        : %s\n",
               voters[i].address);

        printf("Voting Status  : ");

        if (voters[i].hasVoted)
            printf("Voted\n");
        else
            printf("Not Voted\n");

        printf("----------------------------------------\n");
    }
}

/* =========================================================
   CAST VOTE
   ========================================================= */

void castVote(int voterIndex)
{
    int candidateID;
    char confirm;

    if (!electionStarted)
    {
        printf("\n========================================\n");
        printf("        ELECTION IS NOT OPEN\n");
        printf("========================================\n");

        printf("Please wait until the administrator\n");
        printf("starts the election.\n");

        return;
    }

    if (voters[voterIndex].hasVoted)
    {
        printf("\nYou have already voted!\n");
        return;
    }

    if (candidateCount == 0)
    {
        printf("\nNo candidates available.\n");
        return;
    }

    displayCandidates();

    printf("\nEnter Candidate ID to vote: ");
    scanf("%d", &candidateID);

    int candidateIndex =
        findCandidate(candidateID);

    if (candidateIndex == -1)
    {
        printf("\nInvalid Candidate ID!\n");
        return;
    }

    printf("\nYou selected:\n");
    printf("Candidate : %s\n",
           candidates[candidateIndex].name);

    printf("Party     : %s\n",
           candidates[candidateIndex].partyName);

    printf("\nConfirm vote? (Y/N): ");
    scanf(" %c", &confirm);

    if (confirm == 'Y' || confirm == 'y')
    {
        candidates[candidateIndex].votes++;

        voters[voterIndex].hasVoted = 1;

        saveVoters();
        saveCandidates();

        printf("\n========================================\n");
        printf("        VOTE CAST SUCCESSFULLY!\n");
        printf("========================================\n");

        printf("Thank you, %s.\n",
               voters[voterIndex].name);
    }
    else
    {
        printf("\nVote cancelled.\n");
    }
}

/* =========================================================
   START ELECTION
   ========================================================= */

void startElection()
{
    electionStarted = 1;

    printf("\n========================================\n");
    printf("       ELECTION STARTED SUCCESSFULLY\n");
    printf("========================================\n");
}

/* =========================================================
   STOP ELECTION
   ========================================================= */

void stopElection()
{
    electionStarted = 0;

    printf("\n========================================\n");
    printf("        ELECTION STOPPED SUCCESSFULLY\n");
    printf("========================================\n");
}

/* =========================================================
   DISPLAY RESULTS
   ========================================================= */

void displayResults()
{
    if (candidateCount == 0)
    {
        printf("\nNo candidates available.\n");
        return;
    }

    int totalVotes = 0;

    for (int i = 0; i < candidateCount; i++)
    {
        totalVotes += candidates[i].votes;
    }

    printf("\n\n========================================\n");
    printf("           ELECTION RESULTS\n");
    printf("========================================\n");

    printf("\nTotal Registered Voters : %d\n",
           voterCount);

    printf("Total Votes Cast        : %d\n",
           totalVotes);

    printf("Remaining Voters        : %d\n",
           voterCount - totalVotes);

    printf("\n----------------------------------------\n");

    for (int i = 0; i < candidateCount; i++)
    {
        float percentage = 0;

        if (totalVotes > 0)
        {
            percentage =
                ((float)candidates[i].votes /
                 totalVotes) * 100;
        }

        printf("\nCandidate   : %s\n",
               candidates[i].name);

        printf("Party       : %s\n",
               candidates[i].partyName);

        printf("Constituency: %s\n",
               candidates[i].constituency);

        printf("Votes       : %d\n",
               candidates[i].votes);

        printf("Percentage   : %.2f%%\n",
               percentage);

        printf("----------------------------------------\n");
    }

    if (totalVotes == 0)
    {
        printf("\nNo votes have been cast yet.\n");
        return;
    }

    /* Find highest vote count */

    int highestVotes =
        candidates[0].votes;

    for (int i = 1; i < candidateCount; i++)
    {
        if (candidates[i].votes >
            highestVotes)
        {
            highestVotes =
                candidates[i].votes;
        }
    }

    printf("\n========================================\n");
    printf("               WINNER\n");
    printf("========================================\n");

    int winnerCount = 0;

    for (int i = 0; i < candidateCount; i++)
    {
        if (candidates[i].votes == highestVotes)
        {
            printf("\nCandidate : %s",
                   candidates[i].name);

            printf("\nParty     : %s",
                   candidates[i].partyName);

            printf("\nVotes     : %d\n",
                   candidates[i].votes);

            winnerCount++;
        }
    }

    if (winnerCount > 1)
    {
        printf("\nResult: TIE BETWEEN %d CANDIDATES\n",
               winnerCount);
    }
    else
    {
        printf("\nWinner declared successfully.\n");
    }

    printf("========================================\n");
}

/* =========================================================
   FIND VOTER
   ========================================================= */

int findVoter(int voterID)
{
    for (int i = 0; i < voterCount; i++)
    {
        if (voters[i].voterID == voterID)
        {
            return i;
        }
    }

    return -1;
}

/* =========================================================
   FIND CANDIDATE
   ========================================================= */

int findCandidate(int candidateID)
{
    for (int i = 0; i < candidateCount; i++)
    {
        if (candidates[i].candidateID == candidateID)
        {
            return i;
        }
    }

    return -1;
}

/* =========================================================
   SAVE VOTERS
   ========================================================= */

void saveVoters()
{
    FILE *fp;

    fp = fopen("voters.dat", "wb");

    if (fp == NULL)
    {
        printf("\nError opening voter file!\n");
        return;
    }

    fwrite(&voterCount,
           sizeof(int),
           1,
           fp);

    fwrite(voters,
           sizeof(struct Voter),
           voterCount,
           fp);

    fclose(fp);
}

/* =========================================================
   LOAD VOTERS
   ========================================================= */

void loadVoters()
{
    FILE *fp;

    fp = fopen("voters.dat", "rb");

    if (fp == NULL)
    {
        return;
    }

    fread(&voterCount,
          sizeof(int),
          1,
          fp);

    if (voterCount > MAX_VOTERS)
    {
        voterCount = 0;
        fclose(fp);
        return;
    }

    fread(voters,
          sizeof(struct Voter),
          voterCount,
          fp);

    fclose(fp);
}

/* =========================================================
   SAVE CANDIDATES
   ========================================================= */

void saveCandidates()
{
    FILE *fp;

    fp = fopen("candidates.dat", "wb");

    if (fp == NULL)
    {
        printf("\nError opening candidate file!\n");
        return;
    }

    fwrite(&candidateCount,
           sizeof(int),
           1,
           fp);

    fwrite(candidates,
           sizeof(struct Candidate),
           candidateCount,
           fp);

    fclose(fp);
}

/* =========================================================
   LOAD CANDIDATES
   ========================================================= */

void loadCandidates()
{
    FILE *fp;

    fp = fopen("candidates.dat", "rb");

    if (fp == NULL)
    {
        return;
    }

    fread(&candidateCount,
          sizeof(int),
          1,
          fp);

    if (candidateCount > MAX_CANDIDATES)
    {
        candidateCount = 0;
        fclose(fp);
        return;
    }

    fread(candidates,
          sizeof(struct Candidate),
          candidateCount,
          fp);

    fclose(fp);
}

/* =========================================================
   CLEAR INPUT BUFFER
   ========================================================= */

void clearInputBuffer()
{
    int c;

    while ((c = getchar()) != '\n' && c != EOF)
    {
        /* Clear input buffer */
    }
}