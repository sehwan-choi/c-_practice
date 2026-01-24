#include <iostream>
#include <string>
#include <cctype>
#include <vector>
#include <memory>
#include <algorithm>

enum class Subject
{
    Reading,      // 0
    Literature,   // 1
    Math1,        // 2
    Math2,        // 3
    English,      // 4
    History,      // 5
    Physics,      // 6
    Chemistry,    // 7
    Biology,      // 8
    EarthScience, // 9
    ABC,          // 10
    Count         // 11
};

constexpr int SUBJECT_COUNT = static_cast<int>(Subject::Count);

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
    case Subject::ABC:
        return "테스트";
    default:
        return "알 수 없음";
    }
};

class SubjectScore
{
protected:
    Subject subject;
    float score;
public:
    SubjectScore(Subject subject, float score) : subject(subject), score(score) {}
    virtual float getScore() const = 0;

    std::string getSubjectName() const
    {
        return GetSubjectName(subject);
    }

    void changeScore(float newScore)
    {
        if (newScore < 0 || newScore > 100)
        {
            std::cout << "점수는 0에서 100사이여야 합니다." << std::endl;
        }
        else {
            score = newScore;
        }
    }

    Subject getSubject() const
    {
        return subject;
    }
};

class ScienceScore : public SubjectScore
{
private:
    float weight = 1.5f; // 물리 과목의 가중치
public:
    // 부모 클래스(SubjectScore)의 생성자를 호출하여 점수(score) 초기화
    ScienceScore(const Subject subject, int score) : SubjectScore(subject, score) {}
    virtual float getScore() const override
    {
        return score * weight;
    }
};

class MathScore : public SubjectScore
{
private:
    float weight = 2.0f; // 수학1 과목의 가중치

public:
    // 부모 클래스(SubjectScore)의 생성자를 호출하여 점수(score) 초기화
    MathScore(const Subject subject, int score) : SubjectScore(subject, score) {}

    virtual float getScore() const override
    {
        return score * weight;
    }
};

class KoreanScore : public SubjectScore
{
private:
    float weight = 1.5f; // 문학 과목의 가중치

public:
    // 부모 클래스(SubjectScore)의 생성자를 호출하여 점수(score) 초기화
    KoreanScore(const Subject subject, int score) : SubjectScore(subject, score) {}

    virtual float getScore() const override
    {
        return score * weight;
    }
};

class HistoryScore : public SubjectScore
{
private:
    float weight = 2.5f; // 한국사 과목의 가중치
public:
    // 부모 클래스(SubjectScore)의 생성자를 호출하여 점수(score) 초기화
    HistoryScore(const Subject subject, int score) : SubjectScore(subject, score) {}
    virtual float getScore() const override
    {
        return score * weight;
    }
};

class EnglishScore : public SubjectScore
{
private:
    float weight = 1.8f; // 영어 과목의 가중치
public:
    // 부모 클래스(SubjectScore)의 생성자를 호출하여 점수(score) 초기화
    EnglishScore(const Subject subject, int score) : SubjectScore(subject, score) {}
    virtual float getScore() const override
    {
        return score * weight;
    }
};

class ABCScore : public SubjectScore
{
private:
    float weight = 10.0f; // 영어 과목의 가중치
public:
    // 부모 클래스(SubjectScore)의 생성자를 호출하여 점수(score) 초기화
    ABCScore(const Subject subject, int score) : SubjectScore(subject, score) {}
    virtual float getScore() const override
    {
        return score * weight;
    }
};

class SubjectScoreFactory
{
public:
    // 반환형을 스마트 포인터로 변경하여 다형성 지원
    static std::unique_ptr<SubjectScore> create(Subject subject, int score)
    {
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
        case Subject::ABC:
            return std::make_unique<ABCScore>(subject, score);
        default:
            throw std::invalid_argument("Invalid subject");
        }
    };
};

class Student
{
private:
    std::string name;
    int num;
    std::vector<std::unique_ptr<SubjectScore>> scores;

public:
    Student(std::string name, int num) : name(name), num(num) {}
    int getId() const { return num; }
    std::string getName() const { return name; }
    const std::vector<std::unique_ptr<SubjectScore>>& getScores() const { return scores; }
    void addScore(Subject subject, int scoreValue) {
        scores.push_back(SubjectScoreFactory::create(subject, scoreValue));
    }
    void changeScore(Subject subject, int newScore) {
        for (std::unique_ptr<SubjectScore> &score: scores) {
            if (score->getSubject() == subject) {
                score->changeScore(newScore);
                return;
            }
        }
    }

    float total_score() const
    {
        float sum = 0.0f;
        for (const std::unique_ptr<SubjectScore> &score : scores)
        {
            sum += score->getScore();
        }
        return sum;
    }

    void printInfo() const {
        std::cout << getId() << "\t" << getName() << "\t";
        for (int j = 0; j < SUBJECT_COUNT; ++j)
            std::cout << scores[j]->getSubjectName() << " : " << scores[j]->getScore() << "\t";
        std::cout << "총점: " << total_score() << std::endl;
    }
};
 
class Students_info
{
    // 멤버 변수
private:
    std::vector<Student> students;

public:

    Student* findByIdAndName(int id, std::string &name)
    {
        for (Student &student : students)
        {
            if (student.getId() == id && student.getName() == name)
            {
                return &student;
            }
        }

        return nullptr;
    }

    bool hasAddStudent()
    {
        return students.size() < 40;
    }

    void search_info()
    {
        if (students.empty())
        {
            std::cout << "저장된 학생 정보 없음";
            return;
        }

        for (Student &student: students) {
            student.printInfo();
        }
    };

    void search_part_info(int num, std::string &name)
    {
        const Student *student = findByIdAndName(num, name);
        if (student == nullptr)
        {
            std::cout << "해당 학생 존재하지 않음";
            return;
        }

        student->printInfo();
    }

    void addStudent(Student student)
    {
        students.push_back(std::move(student));
    }

    void edit_info(int num, std::string &name)
    {
        Student *student = findByIdAndName(num, name);
        if (student == nullptr)
        {
            std::cout << "해당 학생 존재하지 않음";
            return;
        }

        for (int j = 0; j < SUBJECT_COUNT; j++)
        {
            int score;
            Subject subject = static_cast<Subject>(j);
            std::cout << GetSubjectName(subject) << " : ";
            std::cin >> score;
            student->changeScore(subject, score);
        }
    }
    void del_info(int chk_num, std::string &chk_name)
    {
        students.erase(
            std::remove_if(students.begin(), students.end(),
                           [chk_num, &chk_name](const Student &student)
                           {
                               return student.getId() == chk_num && student.getName() == chk_name;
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
        {
            int chk_num;
            std::string chk_name;
            std::cout << "조회하려는 학생의 번호 : ";
            std::cin >> chk_num;
            std::cout << "조회하려는 학생의 이름 : ";
            std::cin >> chk_name;

            student_info.search_part_info(chk_num, chk_name);
        }
        else if (val == 3)
        {
            bool check = false;
            std::string new_name;
            int new_num;
            std::string new_score;

            std::cout << "번호 : ";
            std::cin >> new_num;
            std::cout << "이름 : ";
            std::cin >> new_name;
            // std::cin.ignore();

            if (!student_info.hasAddStudent())
            {
                std::cout << "더 이상 학생을 추가할 수 없습니다." << std::endl;
                continue;
            }

            Student student = Student(new_name, new_num);
            for (int j = 0; j < SUBJECT_COUNT; j++)
            {
                int score;
                Subject subject = static_cast<Subject>(j);
                std::cout << GetSubjectName(subject) << " : ";
                std::cin >> score;
                student.addScore(subject, score);
            }
            student_info.addStudent(std::move(student));
        }
        else if (val == 4)
        {
            std::string name, edit_name;
            int num, val, studetidx;
            int edit_num = 0, edit_score = 0;

            std::cout << "수정하려는 학생의 번호 : ";
            std::cin >> num;
            std::cout << "수정하려는 학생의 이름 : ";
            std::cin >> name;
            student_info.edit_info(num, name);
        }
        else if (val == 5)
        {

            int chk_num;
            std::string chk_name;
            std::cout << "삭제하려는 학생의 번호 : ";
            std::cin >> chk_num;
            std::cout << "삭제하려는 학생의 이름 : ";
            std::cin >> chk_name;
            student_info.del_info(chk_num, chk_name);
        }
        else
        {
            std::cout << "잘 못 입력하셨습니다. ";
            continue;
        }
    }
    return 0;
}