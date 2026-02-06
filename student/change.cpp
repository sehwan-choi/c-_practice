#include <iostream>
#include <string>
#include <cctype>
#include <vector>
#include <algorithm>

enum Subject
{
    reading,
    literature,
    math1,
    math2,
    english,
    history,
    physics,
    chemical,
    biology,
    geology
};

std::string GetSubjectName(Subject subject)
{
    switch (subject)
    {
    case Subject::reading:
        return "독서";
    case Subject::literature:
        return "문학";
    case Subject::math1:
        return "수학1";
    case Subject::math2:
        return "수학2";
    case Subject::english:
        return "영어";
    case Subject::history:
        return "한국사";
    case Subject::physics:
        return "물리";
    case Subject::chemical:
        return "화학";
    case Subject::biology:
        return "생명과학";
    case Subject::geology:
        return "지구과학";
    default:
        return "알 수 없음";
    }
};

class Score
{
private:
    int score;
    Subject subject;

public:
    Score(int score, Subject subject) : score(score), subject(subject) {}

    int getScore() { return score; }
    Subject getSubject() { return subject; }
    void modifyScore(int sc) { score = sc; }
    float getWeight()
    {
        switch (subject)
        {
        case reading:
        case literature:
            return score * 1.5;
        case math1:
        case math2:
            return score * 2.0;
        case english:
            return score * 1.8;
        case history:
            return score * 2.5;
        case physics:
        case chemical:
        case biology:
        case geology:
            return score * 1.5;
        }
    }

    std::string getSubjectName() {
        return GetSubjectName(subject);
    }
};

class Student
{
private:
    int num;
    std::string name;
    std::vector<Score> scores;

public:
    Student(int num, std::string name) : num(num), name(name) {}
    void setNum(int n) { num = n; }
    void setName(std::string n) { name = n; }
    void addScore(int sc, Subject subject) { scores.push_back(Score(sc, subject)); }
    std::vector<Score> getScores() { return scores; }
    int getNum() { return num;}
    std::string getName() {return name;}
    void modifyScore(int newScore, Subject subject)
    {
        for (auto & score : scores) {
            if (score.getSubject() == subject) {
                score.modifyScore(newScore);
            }
        }
    }
    float getTotal()
    {
        float total = 0.0f ;
        for (auto &score : scores)
        {
            total += score.getWeight();
        }
        return total;
    }
};

class Students_info
{
    // ���? ����
private:
    std::vector<Student> students;

public:
    void search_info()
    {
        if (students.size() != 0)
        {
            for (auto &elem : students)
            {
                for (auto &score : elem.getScores())
                {
                    std::cout << score.getSubjectName() << " : " << score.getScore();
                }
                
                std::cout << "\t����: " << elem.getTotal();
            }
        }
        else
        {
            std::cout << "�����? �л� ���� ����";
        }
    }
 
    Student * findStudentById(int id, const std::string &name)
    {
        for (auto &student : students)
        {
            if (student.getNum() == id && student.getName() == name)
            {
                return &student;
            }
        }
        return nullptr;
    }

    void search_part_info()
    {
        int chk_num;
        std::string chk_name;
        std::cout << "��ȸ�Ϸ��� �л��� ��ȣ : ";
        std::cin >> chk_num;
        std::cout << "��ȸ�Ϸ��� �л��� �̸� : ";
        std::cin >> chk_name;
        bool check = false;

        Student * student = findStudentById(chk_num, chk_name);
        if (student == nullptr) {
            return;
        }

        for (auto &score : student->getScores())
        {
            std::cout << score.getSubjectName() << " : " << score.getScore();
        }

        std::cout << "\t����: " << student->getTotal();
    }

    void input_info()
    {
        std::string new_name;
        int new_num;

        std::cout << "��ȣ : ";
        std::cin >> new_num;
        std::cout << "�̸� : ";
        std::cin >> new_name;

        Student student = Student(new_num, new_name);

        for (int i = 0 ; i < 10 ; i++)
        {
            int score;
            Subject subject = static_cast<Subject>(i);
            std::cout << GetSubjectName(subject) << ":";
            std::cin >> score;
            student.addScore(score, subject);
        }
        students.push_back(student);
    }

    void edit_info()
    {
        std::string name, edit_name;
        int num, val;
        int edit_num = 0, edit_score = 0;
        bool check = false;

        std::cout << "�����Ϸ��� �л��� ��ȣ : ";
        std::cin >> num;
        std::cout << "�����Ϸ��� �л��� �̸� : ";
        std::cin >> name;

        Student *student = findStudentById(num, name);
        if (student == nullptr)
        {
            return;
        }
        
        for (int i ; i < 10 ; i++) {
            Subject subject = static_cast<Subject>(i);
            std::cout << GetSubjectName(subject) << ":";
            int score;
            std::cin >> score;
            student->modifyScore(score, subject);
        }
    }
    void del_info()
    {
        int chk_num;
        std::string chk_name;
        std::cout << "�����Ϸ��� �л��� ��ȣ : ";
        std::cin >> chk_num;
        std::cout << "�����Ϸ��� �л��� �̸� : ";
        std::cin >> chk_name;

        students.erase(
            std::remove_if(students.begin(), students.end(),
                           [chk_num, &chk_name](Student & student)
                           {
                               return student.getNum() == chk_num && student.getName() == chk_name;
                           }),
            students.end());
        std::cout << "�л� ������ �����Ǿ����ϴ�." << std::endl;
    }
};

int main()
{
    Students_info student_info;
    int val;
    while (true)
    {
        std::cout << "\n";
        std::cout << "===================================================" << std::endl;
        std::cout << "	�л� ���� ���� ���α׷�" << std::endl;
        std::cout << "===================================================" << std::endl;
        std::cout << " [1] ��ü ��ȸ" << std::endl;
        std::cout << " [2] �κ� ��ȸ" << std::endl;
        std::cout << " [3] �л� ���� �Է�" << std::endl;
        std::cout << " [4] �л� ���� ����" << std::endl;
        std::cout << " [5] �л� ���� ����" << std::endl;
        std::cout << " [0] ����" << std::endl;

        std::cout << "���� : ";
        std::cin >> val;

        if (val == 0)
            break;
        else if (val == 1)
            student_info.search_info();
        else if (val == 2)
            student_info.search_part_info();
        else if (val == 3)
        {
            student_info.input_info();
            char answer = 'n';
            while (true)
            {
                std::cout << "���? �Է��Ͻðڽ��ϱ�?(y or n) ";
                std::cin >> answer;
                if (answer == 'y')
                    student_info.input_info();
                else
                    break;
            }
        }
        else if (val == 4)
            student_info.edit_info();
        else if (val == 5)
            student_info.del_info();
        else
        {
            std::cout << "�� �� �Է��ϼ̽��ϴ�. ";
            continue;
        }
    }
    return 0;
}