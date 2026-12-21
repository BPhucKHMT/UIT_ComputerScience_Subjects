#include <iostream>
using namespace std;
#include <algorithm>
#include <string>
#include <cmath>
#include <set>

string s;
vector <string> result;
bool visitedIndex[101];
int Dot[101];




void XuLy() { //bỏ vào mảng kết quả

    //int year = stoi(temp.substr(0,4)); //năm
    //int month = stoi(temp.substr(5,2)); //tháng
    //int day = stoi(temp.substr(8,2)); // ngày
    //if(isValid(day,month,year))

}

bool isValid()
{
    string part1 = s.substr(0, Dot[0]); // lấy phần đầu tiên
    string part2 = s.substr(Dot[0], Dot[1] - Dot[0]); // lấy phần thứ 2
    string part3 = s.substr(Dot[1], Dot[2] - Dot[1]); // lấy phần thứ 3
    string part4 = s.substr(Dot[2], s.length() - Dot[2]); // lấy phần cuối cùng
    return true;
}

void Xuat() {
   


    
}

void Try(int i)
{
    for (int j = 0; j < s.length(); j++) 
    {

        if (!visitedIndex[j]) //nếu vị trí này chưa được đặt dấu chấm
        {

            
            visitedIndex[j] = 1;
            Dot[i] = j; //đánh dấu vị trí này đã được đặt dấu chấm


            if (i == 3) // đủ 3 dấu chấm
            {
                if (isValid())
                    XuLy();
            }
            else
            {
                Try(i + 1);
            }

            visitedIndex[j] = 0; // backtrack
        }

    }
}
int main() {

    getline(cin, s);
    Dot[0] = 2;
    Dot[1] = 5;
    Dot[2] = 8; 
    string part1 = s.substr(0, Dot[0]); // lấy phần đầu tiên
    string part2 = s.substr(Dot[0], Dot[1] - Dot[0]); // lấy phần thứ 2
    string part3 = s.substr(Dot[1], Dot[2] - Dot[1]); // lấy phần thứ 3
    //string part4 = s.substr(Dot[2], s.length() - Dot[2]); // lấy phần cuối cùng
    cout << part1 << " " <<part2 << " " << part3 << " " ;
   // Try(0); // gọi hàm Try để tìm đáp án , 0 ở đây là chỉ số từ số 0
    //Xuat();

    return 0;
}