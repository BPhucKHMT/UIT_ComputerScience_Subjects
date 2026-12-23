Hướng dẫn chạy:
+Tải nodejs
+Mở thư mục Source Code
+Terminal : cd Ruler -> npm install -> npm run dev


Bài toán vạch thước:
+Người dùng nhập vào độ dài của thước L và chiều cao h
+ Có thể chọn giữa  thước thẳng hoặc Eke để xem thước sau khi vạch

Ý tưởng thuật toán chính

void rule(int l , int r , int h ){
int m;
if(h>0){
	m = (l+r)/2
	rule(l,m,h-1)
	mark(m,h) //đánh vạch
	rule(m,r,h-1)
}
}