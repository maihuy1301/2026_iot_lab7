## Cách chạy và kiểm chứng
1. Chạy Node-RED cho Bài 1 từ thư mục gốc dự án:
   ```powershell
   npm run bai1
   ```
2. Mở trình duyệt:
   - **Node-RED Editor:** `http://localhost:1880`
   - **Dashboard UI:** `http://localhost:1880/ui`
3. Mở [wokwi.com](https://wokwi.com/projects/new/esp32), copy nội dung 3 file trong `bai1/wokwi/` (`diagram.json`, `sketch.ino`, `libraries.txt`) vào project và nhấn **Start Simulation**.
4. Quan sát trạng thái `✅ ĐÃ XÁC THỰC (esp32_01)` và giá trị các Data Streams `V0`, `V1`, `V3`, `V5` cập nhật trực tiếp (hoặc bấm nút **Giả lập gói tin từ ESP32** trên Dashboard để test nhanh).
