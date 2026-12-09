#include "studentUni.h"
#include <sstream>
#include <fstream>

// 5. main.cpp: 테스트
// 본인이름학번의 네임스페이스안에 parsing클래스3 함수를 정의하세요.
namespace hongyejin2649058
{
    void parsingStudentUni(std::iostream& io)
    {
        io.clear();
        io.seekg(0, std::ios::beg);

        studentUni s;

        std::streambuf* origbuf{std::cout.rdbuf()}; //streambuf = 데이터가 지나가는 통로의 버퍼
        std::cout.rdbuf(nullptr);
        io >> s;
        std::cout.rdbuf(origbuf);

        io.clear();
        io.seekp(0, std::ios::end);

        io << s;
    }
}

int main()
{
    using namespace hongyejin2649058;
    
    studentUni s1;
    s1.setName("Kim");
    s1.setId(1234567);
    s1.setScore(100);
    s1.setGrade('A');
    s1.setMajor("Engineering");
    s1.print();

    studentUni s2{"Lee", 2345678, 90, "Communication"};
    std::cout << s2;

    std::stringstream ss;
    std::string s{"Hong\n2649058 100 Engineering\n"};
   
    ss << s; //std::stringstream 자체가 문자열을 읽고 쓰는 기능을 제공
    parsingStudentUni(ss);
    std::cout << ss.str();

    std::fstream fs{"studentUniio.txt"};
    if (!fs)
    {
        std::cout << "File opening failed.\n";
        std::exit(1);
    }
    
    parsingStudentUni(fs);
    return 0;
}

// stringstream 객체를 선언합니다. 
// string 객체를 선언, 4. 클래스3io.txt의 값으로 초기화합니다. 
// stringstream 객체에 string 객체를 써줍니다. 
// parsing클래스3 함수에 인자 stringstream 객체를 넣어 호출합니다. 
// 표준스트림으로 stringstream 객체의 버퍼값을 출력합니다.  

// fstream 객체를 선언하고 4. 클래스3io.txt 파일을 연결시킵니다. 
// 파일을 잘 읽었는지 체크를 해 준 후 parsing클래스3 함수에 인자로 fstream 객체를 넣어 호출합니다.  