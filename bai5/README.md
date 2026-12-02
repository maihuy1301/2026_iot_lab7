## Cách chạy và kiểm tra đồng bộ Web & Mobile
1. Chạy Node-RED cho Bài 5:
   ```powershell
   npm run bai5
   ```
2. **Kiểm tra trên Web Console:** mở `http://localhost:1880/ui`.
3. **Kiểm tra trên giao diện Mobile:**
   - **Cách 1 (trên điện thoại thật cùng Wi-Fi):** xem IP máy tính (`ipconfig`), mở trình duyệt điện thoại truy cập `http://<IP-MAY-TINH>:1880/ui`.
   - **Cách 2 (trên trình duyệt máy tính):** nhấn `F12` → bật **Toggle Device Toolbar** (`Ctrl+Shift+M`) → chọn kích thước iPhone/Android để kiểm tra căn chỉnh Mobile.
4. Nạp `bai5/wokwi/` lên Wokwi để điều khiển & giám sát đồng bộ toàn bộ 6 Virtual Pins (`V0`–`V5`).
