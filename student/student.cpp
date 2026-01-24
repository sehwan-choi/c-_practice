#include <iostream>
#include <string>
#include <cctype>
#include <sstream>
#include <vector>
#include <memory>
#include <optional>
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
    EarthScience, // 9
    Count
};

constexpr int SUBJECT_COUNT = static_cast<int>(Subject::Count) - 1;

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

class SubjectScore
{
protected:
    Subject subject; // 과목
    float score;     // 자식 클래스들이 공통으로 사용할 변수

public:
    SubjectScore(Subject s, float sc) : subject(s), score(sc)
    {
        if (score < 0 || score > 100)
        {
            throw std::out_of_range("Score must be between 0 and 100.");
        }
    } // 생성자에서 점수 초기화
    // 가상 소멸자 (필수)
    virtual ~SubjectScore() {}

    // 가상 함수 (기본 구현 제공)
    virtual Subject getSubject() const
    {
        return subject;
    }
    virtual float getScore() const = 0;

    virtual void changeScore(float newScore)
    {
        if (newScore < 0 || newScore > 100)
        {
            throw std::out_of_range("Score must be between 0 and 100.");
        }
        score = newScore;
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
        default:
            throw std::invalid_argument("Invalid subject");
        }
    };
};

class Student {
private:
    std::string name;
    int id;
    std::vector<std::unique_ptr<SubjectScore>> scores; // 스마트 포인터로 변경
public:
    Student(std::string name, int id) : name(name), id(id) {}

    void printInfo() const { 
        std::cout << id << "\t" << name << "\t";
        for (const auto& score : scores) {
            std::cout << score->getScore() << "\t"; // 포인터 접근(->) 사용
        }
        std::cout << totalScore() << std::endl;
    }

    float totalScore() const {
        float total = 0.0f;
        for (const auto& score : scores) {
            total += score->getScore(); // 포인터 접근(->) 사용
        }
        return total;
    }

    void modifyScore(Subject subject, int newScore) {
        for (const auto& score : scores) {
            if (score->getSubject() == subject) {
                score->changeScore(newScore);
            }
        }
    }

    void addScore(Subject subject, int score) {
        scores.push_back(SubjectScoreFactory::create(subject, score));
    }

    void modifyScoreAtIndex(int index, int newScore) {
        if (index < 0 || index >= scores.size())
            throw std::out_of_range("Invalid index");

        scores[index]->changeScore(newScore);
    }

    int getId() const { return id; }
    std::string getName() const { return name; }
};

static void printTitle()
{
    std::cout << "번호\t이름\t";

    // Subject Enum의 0번(Reading)부터 9번(EarthScience)까지 순회하며 과목명 출력
    for (int i = 0; i <= SUBJECT_COUNT; ++i)
    {
        std::cout << GetSubjectName(static_cast<Subject>(i)) << "\t";
    }
    std::cout << "총점" << std::endl;
}

class StudentsInfo
{
    // 멤버 변수
private:
    std::vector<Student> students;

public:
    void addStudent(Student student) {
        if (hasAddStudent())
        {
            students.push_back(std::move(student));
        }
    }

    bool hasAddStudent()
    {
        if (students.size() >= 40)
        {
            return false;
        }
        return true;
    }

    std::optional<std::reference_wrapper<Student>> findStudentById(int id, const std::string &name)
    {
        for (auto& student : students) {
            if (student.getId() == id && student.getName() == name) {
                return std::ref(student);
            }
        }
        return std::nullopt;
    }

    void printAllStudents() {
        printTitle();

        for (const auto &student : students)
        {
            student.printInfo();
        }
    }

    void deleteStudent(int id, const std::string &name)
    {
        students.erase(
            std::remove_if(students.begin(), students.end(),
                           [id, &name](const Student& student) {
                               return student.getId() == id && student.getName() == name;
                           }),
            students.end());
    }
};

int main()
{
    StudentsInfo studentInfo;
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
            studentInfo.printAllStudents();
        else if (val == 2)
        {
            std::string new_name;
            int new_num;

            std::cout << "번호 : ";
            std::cin >> new_num;
            std::cout << "이름 : ";
            std::cin >> new_name;

            auto student = studentInfo.findStudentById(new_num, new_name);
            if (student)
            {
                printTitle();
                student->get().printInfo();
            } else
            {
                std::cout << "해당 학생 존재하지 않음" << std::endl;
            }
        }
        else if (val == 3)
        {
            if (!studentInfo.hasAddStudent())
            {
                std::cout << "더 이상 학생을 추가할 수 없습니다." << std::endl;
                continue;
            }
            std::string new_name;
            int new_num;

            std::cout << "번호 : ";
            std::cin >> new_num;
            std::cout << "이름 : ";
            std::cin >> new_name;

            Student student = Student(new_name, new_num);

            for (int i = 0; i <= SUBJECT_COUNT; ++i)
            {
                int score;
                Subject subject = static_cast<Subject>(i);
                std::cout << GetSubjectName(subject) << " : ";
                std::cin >> score;
                // create 함수를 통해 적절한 자식 클래스 객체 생성
                student.addScore(subject, score);
            }

            studentInfo.addStudent(std::move(student));
        }
        else if (val == 4)
        {
            std::string new_name;
            int new_num;

            std::cout << "번호 : ";
            std::cin >> new_num;
            std::cout << "이름 : ";
            std::cin >> new_name;

            auto student = studentInfo.findStudentById(new_num, new_name);

            if (student) {
                for (int i = 0; i <= SUBJECT_COUNT; ++i)
                {
                    int score;
                    Subject subject = static_cast<Subject>(i);
                    std::cout << GetSubjectName(subject) << " : ";
                    std::cin >> score;

                    student->get().modifyScore(subject, score);
                }
                std::cout << "학생 정보 변경이 완료 되었습니다." << std::endl;
            }
            else {
                std::cout << "해당 학생 존재하지 않음" << std::endl;
            }
        }
        else if (val == 5)
        {
            std::string new_name;
            int new_num;

            std::cout << "번호 : ";
            std::cin >> new_num;
            std::cout << "이름 : ";
            std::cin >> new_name;

            studentInfo.deleteStudent(new_num, new_name);
            std::cout << "학생 정보가 삭제되었습니다." << std::endl;
        }
        else
        {
            std::cout << "잘 못 입력하셨습니다. ";
            continue;
        }
    }
    return 0;
}