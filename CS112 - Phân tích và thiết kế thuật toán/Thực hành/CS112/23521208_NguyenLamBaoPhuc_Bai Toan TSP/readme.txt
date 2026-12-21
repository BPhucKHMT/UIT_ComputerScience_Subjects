Cách chạy code :
+Tải nodejs https://nodejs.org/en
+cd Source_Code 
+npm install
+npm run dev 

-Mô tả về game :

-Input : Đây là bài toán TSP nhưng thay vì di chuyển giữa các thành phố , thì input bài này sẽ là các điểm trên bản đồ (Lào , Cam , Thái , Việt Nam ) do người du lịch muốn vậy
-Output : Quãng đường di chuyển ngắn nhất và xuất đường đi

-Các tính năng :
+Người dùng có thể chọn bất kì  điểm nào trên bản đồ  như là các nơi để di chuyển , điểm đầu tiên  được chọn là điểm bắt đầu
+Người dùng có thể đổi vị trí các điểm bằng các cách : kéo điểm trên bản đồ,  sửa tọa độ điểm , hoặc sửa khoảng cách giữa các điểm
+Người dùng có thể chọn giữa PHƯƠNG PHÁP THAM LAM HOẶC  GTHUAT QUAY LUI
+ Có thể click vào nút RESET để reset lại bản đồ

-Ý tưởng  giải quyết các bài toán :
+Em có GIẢI THUẬT QUAY LUI để đưa ra đường đi chính xác cho người dùng , được cài đặt dựa trên bài wecode TSP EXACT ALGORITHM.
+Do khi người dùng chọn trên 10 điểm thì QUAY LUI sẽ bị treo do độ phức tạp cao nên em có thêm  THAM LAM để cho lời giải tương đối tránh bị treo web
+Việc tính đường đi của các điểm có tọa độ (x,y) sẽ được tính bằng tổng khoảng cách Euclid giữa 2 đỉnh * scale ( với scale là tỉ lệ thu nhỏ của bản đồ so với thực tế)
