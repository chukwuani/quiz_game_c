#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_QUESTIONS 15
#define MAX_ANSWERS 4

#define ANSI_RED "\x1b[31m"
#define ANSI_YELLOW "\x1b[33m"
#define ANSI_CYAN "\x1b[36m"
#define ANSI_BLUE "\x1b[34m"
#define ANSI_GREEN "\x1b[32m"
#define ANSI_MAGENTA "\x1b[35m"
#define ANSI_RESET "\x1b[0m"

typedef struct
{
    int id;
    char question[1024];
    char correct_answer[1024];
    char incorrect_answers[3][1024];
} Question;

Question questions[MAX_QUESTIONS] = {
    {1,  "What is Theology the study of?", "Religion", {"Trees", "Children", "Blood"}},
    {2,  "What did Marie Curie die of on 4th July, 1934?", "Radiation poisoning", {"Drowning", "She was hit by a car", "She was struck by lightning"}},
    {3,  "During World War I, which strait between the Aegean and the Sea of Marmara was unsuccessfully contested by the Allies in 1915?", "The Dardanelles", {"The Bering Strait", "The English Channel", "The Panama Canal"}},
    {4,  "What was Alexander The Great's wife's name?", "Roxana", {"Claudia", "Diana", "Helen"}},
    {5,  "What is Cryology the study of?", "Very low temperatures", {"Lightning", "Measurement", "Victorian literature"}},
    {6,  "Which technology was first developed for the U.S. military and is now used for navigation?", "GPS", {"BPS", "LPS", "TPS"}},
    {7,  "The language 'Northern Kurdish' belongs to which language family?", "Indo-European", {"Niger-Congo", "Koreanic", "Turkic"}},
    {8,  "When was COVID-19 declared a Global Pandemic?", "2020", {"2019", "2021", "2018"}},
    {9,  "Which word is defined as 'the day before yesterday'?", "Nudiustertian", {"Poppycock", "Widdershins", "Erinaceous"}},
    {10, "Who was the Taj Mahal built in memory of?", "Mumtaj Mahal", {"Taj Bodhi", "Lugah Taj", "Mahal Mahore"}},
    {11, "Which influential historical person was a French military and political leader in the late 18th and early 19th centuries?", "Napoleon Bonaparte", {"Vasco da Gama", "Louis XVI", "Charles de Gaulle"}},
    {12, "In Greek mythology, who were the inspirational sister goddesses that were born to Mnemosyne?", "The muses", {"The graces", "The fates", "The sirens"}},
    {13, "What is Micrology the study of?", "the science of preparing and handling microscopic objects for study", {"relationships within families particularly with a view to constructing family trees", "cetaceans - whales, dolphins, and porpoise", "a set of words and/or phrases, usually in relation to some particular canon or field of study"}},
    {14, "Which country's name is derived from a name which means 'Land of the Angles'?", "England", {"Angola", "Switzerland", "Bangladesh"}},
    {15, "What disease may be diagnosed by checking Vitamin B12 levels and is characterized by a lack of red blood cells?", "Anemia", {"Diabetes", "Cancer", "Arthritis"}},
};

void print_correct_answer(int is_correct, Question q)
{
    printf("%s\n", is_correct ? ANSI_GREEN "✅ Correct!" ANSI_RESET : ANSI_RED "❌ Wrong" ANSI_RESET);

    if (!is_correct)
    {
        printf("Correct Answer: %s\n", q.correct_answer);
    }
}

void randomize_answers(char answers[4][1024], Question q, int random_number)
{
    int j = 0;

    for (int i = 0; i < MAX_ANSWERS; i++)
    {
        if (i == random_number)
        {
            strcpy(answers[i], q.correct_answer);
        }
        else
        {
            strcpy(answers[i], q.incorrect_answers[j++]);
        }
    }
}

void print_question_title(Question q, int total_questions)
{
    printf("\n");
    printf("Question %d of %d\n", q.id, total_questions);
    printf(ANSI_BLUE "%s\n" ANSI_RESET, q.question);
}

void print_welcome_message()
{
    puts(ANSI_MAGENTA "### ULTIMATE TRIVIA QUIZ ###" ANSI_RESET);
    puts("Test Your Knowledge Across Multiple Categories!\n");

    puts("Instructions: Answer by typing A, B, C, or D (case insensitive)");
    printf("Press " ANSI_GREEN "\"Enter\"" ANSI_RESET " to start the quiz...");
}

void print_goodbye_message()
{
    printf(ANSI_CYAN "Thanks for playing! Goodbye! 🚀\n" ANSI_RESET);
}

void clear_screen()
{
    printf("\x1b[2J\x1b[3J\x1b[H");
}

void clear_lines(int n)
{
    for (int i = 0; i < n; i++)
    {
        printf("\033[A\033[2K"); // Move cursor up one line, then clear the line
    }
    printf("\r"); // Return cursor to the beginning of the current line
}

int main()
{
    setbuf(stdout, NULL);
    srand(time(NULL));

    print_welcome_message();

    int ch = getchar();

    int start = 0;
    
    if (ch == 10)
        start = 1;

    while (start)
    {
        int score = 0;
        int percentage = 0;
        int total_questions = sizeof(questions) / sizeof(questions[0]);

        for (int i = 0; i < MAX_QUESTIONS; i++)
        {
            print_question_title(questions[i], total_questions);

            char answers[4][1024];
            int random_number = rand() % MAX_ANSWERS;

            char user_answer;
            int user_answer_index = 0;

            randomize_answers(answers, questions[i], random_number);

            printf("A) %s\n", answers[0]);
            printf("B) %s\n", answers[1]);
            printf("C) %s\n", answers[2]);
            printf("D) %s\n", answers[3]);

            printf("Your Answer: ");

            scanf(" %c", &user_answer);
            user_answer = tolower(user_answer);

            switch (user_answer)
            {
            case 'a':
                user_answer_index = 0;
                break;
            case 'b':
                user_answer_index = 1;
                break;
            case 'c':
                user_answer_index = 2;
                break;
            case 'd':
                user_answer_index = 3;
                break;
            default:
                break;
            }

            clear_lines(6);

            int is_correct = user_answer_index == random_number;
            score += is_correct;

            print_correct_answer(is_correct, questions[i]);
        }

        percentage = (score * 100) / total_questions;
        printf("\n");
        printf(ANSI_GREEN "Quiz Complete!\n" ANSI_RESET);

        if (percentage > 90)
        {
            printf(ANSI_GREEN "Outstanding! You're a trivia champion!" ANSI_RESET "\n");
        }
        else if (percentage > 75)
        {
            printf(ANSI_GREEN "Great job!" ANSI_RESET "\n");
        }
        else if (percentage > 60)
        {
            printf(ANSI_YELLOW "Good effort!" ANSI_RESET "\n");
        }
        else
        {
            printf(ANSI_RED "Keep practicing!" ANSI_RESET "\n");
        }

        printf("Summary: Correct answers: %d | Wrong: %d\n", score, total_questions - score);
        printf("Play Again? (Y/N): ");

        char play_again;
        scanf(" %c", &play_again);
        play_again = tolower(play_again);

        if (play_again == 'y')
        {
            clear_screen();
            print_welcome_message();
            printf("\n");

            start = 1;
        }
        else
        {
            print_goodbye_message();
            start = 0;
        }
    }

    return 0;
}