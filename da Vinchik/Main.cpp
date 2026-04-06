#include <iostream>
#include <string>
using namespace std;

#define MAX_PEOPLE 100
#define MAX_NAME 50

//Структура для хранения графа
class SocialGraph 
{
private:
    string people[MAX_PEOPLE];     //имена людей
    int matrix[MAX_PEOPLE][MAX_PEOPLE]; //матрица смежности
    int peopleCount;                //количество людей

    //Поиск индекса человека по имени
    int findPersonIndex(string name) 
    {
        for (int i = 0; i < peopleCount; i++) 
        {
            if (people[i] == name) 
            {
                return i;
            }
        }
        return -1;
    }

public:
    //Конструктор
    SocialGraph() {
        peopleCount = 0;
        for (int i = 0; i < MAX_PEOPLE; i++) 
        {
            for (int j = 0; j < MAX_PEOPLE; j++) 
            {
                matrix[i][j] = 0;
            }
        }
    }

    //Добавление человека
    void addPerson(string name) 
    {
        if (findPersonIndex(name) == -1 && peopleCount < MAX_PEOPLE) 
        {
            people[peopleCount] = name;
            peopleCount++;
        }
    }

    //Добавление связи
    void addFriendship(string person1, string person2) 
    {
        int index1 = findPersonIndex(person1);
        int index2 = findPersonIndex(person2);

        if (index1 != -1 && index2 != -1) 
        {
            matrix[index1][index2] = 1;
            matrix[index2][index1] = 1;
        }
    }

    //Нахождение расстояния между людьми (BFS)
    int findDistance(int start, int end) 
    {
        if (start == end) return 0;

        int queue[MAX_PEOPLE];
        int dist[MAX_PEOPLE];
        bool visited[MAX_PEOPLE];
        int front = 0, rear = 0;

        //Инициализация
        for (int i = 0; i < peopleCount; i++) 
        {
            visited[i] = false;
            dist[i] = -1;
        }

        visited[start] = true;
        dist[start] = 0;
        queue[rear++] = start;

        while (front < rear) 
        {
            int current = queue[front++];

            for (int i = 0; i < peopleCount; i++) 
            {
                if (matrix[current][i] == 1 && !visited[i]) 
                {
                    visited[i] = true;
                    dist[i] = dist[current] + 1;

                    if (i == end) 
                    {
                        return dist[i];
                    }

                    queue[rear++] = i;
                }
            }
        }

        return -1;
    }

    //Поиск всех пар с расстоянием не более 3
    void findPairsWithinThreeHandshakes() {
        cout << "\nПары знакомств через три рукопожатия (расстояние <= 3):\n";
        cout << "================================================\n";

        bool found = false;

        for (int i = 0; i < peopleCount; i++) 
        {
            for (int j = i + 1; j < peopleCount; j++) 
            {
                int distance = findDistance(i, j);

                if (distance != -1 && distance <= 3) 
                {
                    cout << people[i] << " и " << people[j]
                        << " -> расстояние: " << distance;

                        if (distance == 1) cout << " (прямые друзья)";
                        else if (distance == 2) cout << " (через одного друга)";
                        else if (distance == 3) cout << " (через двух друзей)";

                        cout << endl;
                        found = true;
                }
            }
        }

        if (!found) 
        {
            cout << "Нет пар с расстоянием не более 3\n";
        }
    }

    //Вывод всех связей
    void printGraph() {
        cout << "\nСоциальный граф:\n";
        for (int i = 0; i < peopleCount; i++) 
        {
            cout << people[i] << " дружит с: ";
            bool hasFriends = false;
            for (int j = 0; j < peopleCount; j++) 
            {
                if (matrix[i][j] == 1) 
                {
                    cout << people[j] << " ";
                    hasFriends = true;
                }
            }
            if (!hasFriends) 
            {
                cout << "нет друзей";
            }
            cout << endl;
        }
    }
};

int main() 
{
    SocialGraph graph;

    //Пример из задачи
    cout << "СОЦИАЛЬНЫЙ ГРАФ - ПОИСК ЗНАКОМСТВ ЧЕРЕЗ 3 РУКОПОЖАТИЯ\n";
    cout << "================================================\n";

    //Добавляем людей
    graph.addPerson("Анна");
    graph.addPerson("Борис");
    graph.addPerson("Виктор");
    graph.addPerson("Галина");
    graph.addPerson("Дмитрий");
    graph.addPerson("Елена");
    graph.addPerson("Женя");
    graph.addPerson("Олег");

    //Добавляем связи (дружбу)
    graph.addFriendship("Анна", "Борис");
    graph.addFriendship("Анна", "Виктор");
    graph.addFriendship("Борис", "Галина");
    graph.addFriendship("Виктор", "Галина");
    graph.addFriendship("Галина", "Дмитрий");
    graph.addFriendship("Дмитрий", "Елена");
    graph.addFriendship("Елена", "Женя");
    graph.addFriendship("Женя", "Олег");

    //Выводим граф
    graph.printGraph();

    //Находим пары с расстоянием <= 3
    graph.findPairsWithinThreeHandshakes();

    return 0;
}