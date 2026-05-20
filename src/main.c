#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_QUESTIONS 10
#define MAX_ANSWERS 4

typedef struct
{
    int id;
    char question[1024];
    char correct_answer[1024];
    char incorrect_answers[3][1024];
} Question;

Question questions[MAX_QUESTIONS] = {
    {1, "In Greek mythology, who solved the riddle of the Sphinx?", "Oedipus", {"Jason", "Hercules", "Perseus"}},
    {2, "Which city is believed to be the birthplace of Jesus of Nazareth?", "Bethlehem", {"Jerusalem", "Jericho", "Nazareth"}},
    {3, "Who Said \"Will No-One Rid Me Of This Turbulent Priest\"?", "Henry II", {"William I", "Richard III", "Henry VIII"}},
    {4, "If someone typed the letters 'IDC' in a message, what would they mean?", "I don't care", {"Interdependent carers", "In da crew", "I'm doing crap"}},
    {5, "What was the primary language of the Aztecs?", "Nahuatl", {"Mayan", "Mixtec", "Otomi"}},
    {6, "Who caused outrage with the quote 'We are more popular than Jesus now'?", "John Lennon", {"Muhammad Ali", "Josef Stalin", "Geri Halliwell"}},
    {7, "What is the term for a canis lupus that prefers to live independent of others or leaves its pack?", "Lone Wolf", {"Black Sheep", "Han Solo", "Alpha Male"}},
    {8, "For what is the eighteenth and nineteenth century sailor Sir Francis Beaufort best remembered?", "His System Of Wind Force Indicators", {"Being the first person to circumnavigate the globe alone", "Discovering Hawaii", "Surviving adrift at sea for 2 weeks"}},
    {9, "In modern non-rigid airships, what gas replaced the explosive hydrogen gas used in past airships?", "Helium", {"Nitrogen", "Oxygen", "Carbon dioxide"}},
    {10, "Which iconic car did Austin And Morris launch in 1959?", "Mini", {"Beetle", "Porsche 911", "E-Type"}},
};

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

    puts("### ULTIMATE TRIVIA QUIZ ###");
    puts("Test Your Knowledge Across Multiple Categories!\n");

    puts("Instructions: Answer by typing A, B, C, or D");
    printf("Press Enter to start the quiz...");

    int ch = getchar();
    int start_quiz = 0;

    if (ch == 10)
        start_quiz = 1;

    while (start_quiz)
    {
        int i = 0;
        int score = 0;
        for (i = 0; i < MAX_QUESTIONS; i++)
        {
            printf("\n");
            printf("Question %d of %d\n", questions[i].id, MAX_QUESTIONS);
            printf("Question: %s\n", questions[i].question);

            // Randomize answers
            char *answers[1024];
            int random_number = rand() % MAX_ANSWERS;
            int j = 0;

            for (int k = 0; k < MAX_ANSWERS; k++)
            {
                if (k == random_number)
                {
                    answers[k] = questions[i].correct_answer;
                }
                else
                {
                    answers[k] = questions[i].incorrect_answers[j++];
                }
            }

            printf("A) %s\n", answers[0]);
            printf("B) %s\n", answers[1]);
            printf("C) %s\n", answers[2]);
            printf("D) %s\n", answers[3]);

            char user_answer[1024];
            fgets(user_answer, sizeof(user_answer), stdin);

            user_answer[strlen(user_answer) - 1] = '\0';
            user_answer[0] = tolower(user_answer[0]);

            int selected_option = 0;
            switch (user_answer[0])
            {
            case 'a':
                selected_option = 0;
                break;
            case 'b':
                selected_option = 1;
                break;
            case 'c':
                selected_option = 2;
                break;
            case 'd':
                selected_option = 3;
                break;
            default:
                break;
            }

            clear_lines(6);
            score += selected_option == random_number;
            printf("%s\n", selected_option == random_number ? "✅ Correct!" : "❌ Wrong");

            if (selected_option != random_number)
            {
                printf("Correct Answer: %s\n", questions[i].correct_answer);
            }
        }

        printf("\n");
        printf("Quiz Complete!\n");
        printf("Summary: Correct answers: %d | Wrong: %d\n", score, MAX_QUESTIONS - score);

        break;
    }

    return 0;
}