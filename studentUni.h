// 3. 클래스3.h: 클래스1을 공개적으로 상속하는 클래스3 정의
// 1의 본인이름학번의 네임스페이스 안에 클래스를 정의하고 멤버함수들도 모두 인라인으로 구현합니다.
// private
// -멤버 추가
// -추가한 멤버의 조건이 맞지 않을 경우 프로그램 종료하는 test멤버함수
// public 멤버함수
// -생성자: 모든 멤버변수 초기화, 기본값 설정, 클래스1 생성자 호출, test멤버함수 호출
// -접근함수들: 추가한 멤버 get, set함수
// -print(재정의)
// -출력연산자<<
// -입력연산자>>
#include "student.h"

namespace hongyejin2649058
{
    class studentUni : public student
    {
        std::string major;
        void testMajor()
        {
            if (major[0] >= '0' && major[0] <= '9')
            {
                std::cout << "Invalid Major" << std::endl;
                std::exit(1);
            }
        }
    public:
        studentUni(const std::string& n = "No name", int d = 1234567, int s = 0, const std::string& m = "no major")
        :student{n,d,s}, major{m}
        {
            testMajor();
        }
        const std::string& getMajor() const {return major;}; //major의 자료형인 std::string으로 받
        void setMajor(std::string m) {major = m; testMajor();};
        void print(std::ostream& os = std::cout) const
        {
            student::print(os);//상속받은 student의 내용도 출력해야하므로 student의 print 사용
            os << "Major: " << major << '\n';
        } //print 재정의: 부모 클래의 함수를 자식 클래스의 상황에 맞게 다시 정의하는 것
        friend std::ostream& operator<<(std::ostream& os, const studentUni& s)
        {
            s.print(os);
            return os; //연속 출력을 가능하게 하기 위함
        }
        friend std::istream& operator>>(std::istream& is, studentUni& s) 
        //studentUni에 &을 안 붙이면 참조가 안되기 때문에 해당 작업이 끝나면 값이 날라간다고 생각해야 함!
        {
            is >> static_cast<student&>(s); 
            std::cout << "Enter the major: "; 
            //이건 studentUni를 읽을 때 필요없는 것
            //그래서 parsingStudentUni에서 rdbuf사용해서 없애주고 읽는 
            is >> s.major;  //이제 studentUni의 public 멤버변수 입력
            s.testMajor();
            return is;
            //txt파일 설명 보충: 파일을 왜 저딴식으로 적냐? 왜냐하면 getline으로 입력한 것은 줄바꿈이 나올 때까지 읽고
            //>>로 입력한 것은 줄바꿈이나 공백을 기준으로 읽기 때문에 저렇게 쓴거다!
        }
    };
}