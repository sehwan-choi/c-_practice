#include <iostream>
#include <string>
#include <cctype>
#include <vector> 
#include <memory>
#include <algorithm>

enum class Subject
{
    Reading,     // 0
    Literature,  // 1
    Math1,       // 2
    Math2,       // 3
    English,     // 4
    History,     // 5
    Physics,     // 6
    Chemistry,   // 7
    Biology,     // 8
    EarthScience // 9
};

// Enum 값을 한글 문자열로 변환해주는 함수 추가
std::string GetSubjectName(Subject subject)
{
    switch (subject)
    {
    case Subject::Reading:
        return "독서";
    case Subject::Literature:
        return "문학";
    case Subject::Math1:
        return "수학1";
    case Subject::Math2:
        return "수학2";
    case Subject::English:
        return "영어";
    case Subject::History:
        return "한국사";
    case Subject::Physics:
        return "물리";
    case Subject::Chemistry:
        return "화학";
    case Subject::Biology:
        return "생명과학";
    case Subject::EarthScience:
        return "지구과학";
    default:
        return "알 수 없음";
    }
};

class SubjectScore {
protected:
    Subject subject;
    int score;

    void validateScore(int sc)
    {
        if (sc < 0 || sc > 100)
        {
            throw std::out_of_range("Score must be between 0 and 100.");
        }
    }

public:
    SubjectScore(Subject s, int sc): subject(s), score(sc) {
        validateScore(sc);
    }

    void changeScore(int sc)
    {
        validateScore(sc);
        score = sc;
    }

    virtual float getScore() const = 0;

    std::string getSubjectName() {
        return GetSubjectName(subject);
    }

    Subject getSubject() {
        return subject;
    }
};

class KoreanScore : public SubjectScore {
private:
    float weight = 1.5f;
public:
    KoreanScore(Subject s, int sc) : SubjectScore(s, sc) {}

    virtual float getScore() const override
    {
        return score * weight;
    }
};

class MathScore : public SubjectScore
{
private:
    float weight = 2.0f;

public:
    MathScore(Subject s, int sc) : SubjectScore(s, sc) {}

    virtual float getScore() const override
    {
        return score * weight;
    }
};

class EnglishScore : public SubjectScore
{
private:
    float weight = 1.8f;

public:
    EnglishScore(Subject s, int sc) : SubjectScore(s, sc) {}

    virtual float getScore() const override
    {
        return score * weight;
    }
};

class ScienceScore : public SubjectScore
{
private:
    float weight = 1.5f;

public:
    ScienceScore(Subject s, int sc) : SubjectScore(s, sc) {}

    virtual float getScore() const override
    {
        return score * weight;
    }
};

class HistoryScore : public SubjectScore
{
private:
    float weight = 1.5f;

public:
    HistoryScore(Subject s, int sc) : SubjectScore(s, sc) {}

    virtual float getScore() const override
    {
        return score * weight;
    }
};

static std::unique_ptr<SubjectScore> createSubjectScore(Subject subject, int score) {
    switch (subject)
    {
    case Subject::Reading:
    case Subject::Literature:
        return std::make_unique<KoreanScore>(subject, score);
    case Subject::Math1:
    case Subject::Math2:
        return std::make_unique<MathScore>(subject, score);
    case Subject::English:
        return std::make_unique<EnglishScore>(subject, score);
    case Subject::History:
        return std::make_unique<HistoryScore>(subject, score);
    case Subject::Physics:
    case Subject::Chemistry:
    case Subject::Biology:
    case Subject::EarthScience:
        return std::make_unique<ScienceScore>(subject, score);
    default:
        throw std::invalid_argument("Invalid subject");
    }
};

class Student {
private:
    int num;
    std::string name;
    std::vector<std::unique_ptr<SubjectScore>> scores;

public:
    Student(int newNum, std::string newName) : num(newNum), name(newName) {};

    const int getNum() const {
        return num;
    };

    const std::string getName() const {
        return name;
    };

    const std::vector<std::unique_ptr<SubjectScore>> & getScores() const {
        return scores;
    };

    void changeScore(Subject subject, int newScore) {
        for (std::unique_ptr<SubjectScore> & score : scores) {
            if (score->getSubject() == subject) {
                score->changeScore(newScore);
                return;
            }
        }
    }

    void addScore(Subject subject, int score) {
        scores.push_back(createSubjectScore(subject, score));
    }

    float total_score()
    {
        float sum = 0.0f;
        for (int i = 0; i < 10; i++)
        {
            sum += scores[i]->getScore();
        }
        return sum;
    }
};

class Students_info
{
    // 멤버 변수
private:
    std::vector<Student> students;

public:

    void search_info()
    {
        if (students.empty())
        {
            std::cout << "저장된 학생 정보 없음";
            return;
        }

        for (Student & student: students)
        {
            std::cout << student.getNum() << "\t" << student.getName();
            const std::vector<std::unique_ptr<SubjectScore>> &score = student.getScores();
            for (int j = 0; j < 10; ++j)
                std::cout << score[j]->getSubjectName() << " : " << score[j]->getScore() << "\t";
            std::cout << "총점 : " << student.total_score() << std::endl;
        }
    };

    Student * findByIdAndName(int num, std::string name) {
        for (Student & student: students) {
            if (student.getNum() == num && student.getName() == name)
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
        std::cout << "조회하려는 학생의 번호 : ";
        std::cin >> chk_num;
        std::cout << "조회하려는 학생의 이름 : ";
        std::cin >> chk_name;

        Student * student = findByIdAndName(chk_num, chk_name);

        if (student == nullptr)
        {
            std::cout << "해당 학생 존재하지 않음";
            return;
        }

        std::cout << student->getNum() << "\t" << student->getName();
        const std::vector<std::unique_ptr<SubjectScore>> &score = student->getScores();
        for (int j = 0; j < 10; ++j)
            std::cout << score[j]->getSubjectName() << " : " << score[j]->getScore() << "\t";
        std::cout << "총점 : " << student->total_score() << std::endl;
    }

    void addStudent(Student student) {
        if (students.size() < 40) {
            students.push_back(std::move(student));
        }
    }

    void input_info()
    {
        bool check = false;
        std::string new_name;
        int new_num;

        std::cout << "번호 : ";
        std::cin >> new_num;
        std::cout << "이름 : ";
        std::cin >> new_name;
        std::cin.ignore();

        if (students.size() > 40)
        {
            std::cout << "정원 초과";
            return;
        }

        Student student = Student(new_num, new_name);

        for (int j = 0; j < 10; j++)
        {
            int score;
            Subject subject = static_cast<Subject>(j);
            std::cout << GetSubjectName(subject) << " : ";
            std::cin >> score;

            student.addScore(subject, score);
        }
        
        addStudent(std::move(student));
    }

    void edit_info()
    {
        std::string name, edit_name;
        int num, val, studetidx;
        int edit_num = 0, edit_score = 0;

        std::cout << "수정하려는 학생의 번호 : ";
        std::cin >> num;
        std::cout << "수정하려는 학생의 이름 : ";
        std::cin >> name;

        Student * student = findByIdAndName(num, name);

        if (student == nullptr)
        {
            std::cout << "해당 학생 존재하지 않음";
            return;
        }

        for (int j = 0; j < 10; j++)
        {
            int score;
            Subject subject = static_cast<Subject>(j);
            std::cout << GetSubjectName(subject) << " : ";
            std::cin >> score;

            student->changeScore(subject, score);
        }
    }
    void del_info()
    {
        int chk_num;
        std::string chk_name;
        std::cout << "삭제하려는 학생의 번호 : ";
        std::cin >> chk_num;
        std::cout << "삭제하려는 학생의 이름 : ";
        std::cin >> chk_name;

        Student *student = findByIdAndName(chk_num, chk_name);
        if (student == nullptr)
        {
            std::cout << "해당 학생 존재하지 않음";
            return;
        }

        students.erase(
            std::remove_if(students.begin(), students.end(),
                           [chk_num, &chk_name](const Student &student)
                           {
                               return student.getNum() == chk_num && student.getName() == chk_name;
                           }),
            students.end());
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
        std::cout << "	학생 정보 관리 프로그램" << std::endl;
        std::cout << "===================================================" << std::endl;
        std::cout << " [1] 전체 조회" << std::endl;
        std::cout << " [2] 부분 조회" << std::endl;
        std::cout << " [3] 학생 정보 입력" << std::endl;
        std::cout << " [4] 학생 정보 수정" << std::endl;
        std::cout << " [5] 학생 정보 삭제" << std::endl;
        std::cout << " [0] 종료" << std::endl;

        std::cout << "선택 : ";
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
                std::cout << "계속 입력하시겠습니까?(y or n) ";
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
            std::cout << "잘 못 입력하셨습니다. ";
            continue;
        }
    }
    return 0;
}