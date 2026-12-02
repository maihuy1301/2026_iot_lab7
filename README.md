## 1. Cấu trúc thư mục

| Thư mục | Nội dung | Lệnh chạy nhanh |
| :--- | :--- | :--- |
| `bai1/` | **Bài 1 (Lớp):** Template `"Smart Environment"`, Data Streams (`V0`–`V5`), xác thực `Device ID` / `Auth Token` | `npm run bai1` |
| `bai2/` | **Bài 2 (Lớp):** Widget hiển thị thời gian thực (`Gauge` & `Value Display`) | `npm run bai2` |
| `bai3/` | **Bài 3 (Lớp):** Biểu đồ lịch sử (`Line Chart`) Độ ẩm (`V1`) & Ánh sáng (`V2`) theo `Live / 1h / 1d` | `npm run bai3` |
| `bai4/` | **Bài 4 (Lớp):** Điều khiển hai chiều (`Switch V3`, `Button`, `Slider V4: 0–100%`) | `npm run bai4` |
| `bai5/` | **Bài 5 (Lớp):** Bố cục Dashboard hoàn chỉnh đồng bộ Web & Mobile | `npm run bai5` |
| `bai1_vn/` | **Bài 1 (Về nhà):** Trạm quan sát môi trường hoàn chỉnh (2 Gauge, 1 Line Chart, 1 Value Display, trễ < 5s) + `simulator.py` | `npm run bai1_vn` |
| `bai2_vn/` | **Bài 2 (Về nhà):** Cảnh báo tự động `> 35°C` (Push Notification `ntfy.sh`, Gauge đổi đỏ, `Event Log`) + `simulator.py` | `npm run bai2_vn` |
| `bai3_vn/` | **Bài 3 (Về nhà):** Phân quyền đa người dùng (`admin` toàn quyền / `viewer` Read-only, tạo tài khoản phụ) | `npm run bai3_vn` |

---

## 2. Hướng dẫn chạy nhanh

### Bước 1: Khởi chạy Node-RED cho bài muốn thực hành
(Gói `node-red` và `node-red-dashboard` đã được cài sẵn trong thư mục dự án. Nếu mang sang máy khác, chỉ cần chạy `npm install` 1 lần.)

```powershell
# Ví dụ chạy Bài 1 về nhà:
npm run bai1_vn
```
Sau khi khởi động, mở trình duyệt:
- **Node-RED Dashboard UI:** `http://localhost:1880/ui`
- **Node-RED Flow Editor:** `http://localhost:1880`

> Lưu ý: Chỉ chạy **1 bài tại 1 thời điểm** (nhấn `Ctrl + C` để dừng bài cũ trước khi chuyển bài mới).

### Bước 2: Chạy mạch mô phỏng trên Wokwi (Web hoặc trực tiếp trong VS Code)
Mỗi thư mục đều có sẵn thư mục con `wokwi/` gồm đầy đủ 5 file:
- `diagram.json` (sơ đồ nối dây phần cứng ESP32, DHT22, LDR, LED, Buzzer)
- `sketch.ino` (code ESP32 kết nối Wi-Fi `Wokwi-GUEST` và MQTT `broker.emqx.io`)
- `libraries.txt` (danh sách thư viện cho Wokwi Web)
- `platformio.ini` & `wokwi.toml` (cấu hình build & chạy trực tiếp trong **VS Code**)

**Cách A – Chạy trực tiếp trên VS Code (Wokwi Simulator + PlatformIO):**
1. Cài 2 extension trên VS Code: **PlatformIO IDE** (`platformio.platformio-ide`) và **Wokwi Simulator** (`wokwi.wokwi-vscode`).
2. Nhấn `Ctrl + Shift + P` → chọn `Wokwi: Request a new License` để kích hoạt license miễn phí.
3. Mở thư mục `wokwi/` của bài cần chạy bằng VS Code (**File → Open Folder...** → chọn ví dụ `bai1/wokwi`).
4. Nhấn nút **Build** (`✓`) của PlatformIO ở thanh trạng thái dưới cùng để tạo `.pio/build/esp32dev/firmware.bin`.
5. Mở file `diagram.json` → nhấn nút **Start Simulation** (hoặc `Ctrl + Shift + P` → `Wokwi: Start Simulator`).

**Cách B – Chạy nhanh trên trình duyệt (Wokwi Web):**
1. Truy cập [wokwi.com/projects/new/esp32](https://wokwi.com/projects/new/esp32).
2. Dán nội dung 3 file `diagram.json`, `sketch.ino`, và `libraries.txt` từ bài tương ứng.
3. Nhấn nút **Start Simulation** (màu xanh).

### Bước 3: Hoặc chạy nhanh bằng Script Python giả lập (Bài về nhà)
Không cần cài thư viện ngoài (dùng thư viện chuẩn Python gửi trực tiếp tới Node-RED):
```powershell
python bai1_vn/simulator.py
python bai2_vn/simulator.py
python bai3_vn/simulator.py
```

---

## 3. Bảng ánh xạ Virtual Pins (Template `Smart Environment`)
- **MQTT Broker:** `broker.emqx.io:1883`
- **Base Topic:** `iot_lab7/smart_env/esp32_01`
- **Device ID:** `esp32_01` | **Auth Token:** `LAB7_SMART_ENV_TOKEN_2026`

| Virtual Pin | Ý nghĩa | Phần cứng Wokwi | Topic MQTT |
| :--- | :--- | :--- | :--- |
| `V0` | Nhiệt độ (`°C`, 0–50) | DHT22 (GPIO 15) | `.../v0` & `.../telemetry` |
| `V1` | Độ ẩm (`%`, 0–100) | DHT22 (GPIO 15) | `.../v1` & `.../telemetry` |
| `V2` | Ánh sáng (`%`, 0–100) | LDR Sensor (`AO` → GPIO 34) | `.../v2` & `.../telemetry` |
| `V3` | Công tắc Đèn LED 1 (`0`/`1`) | LED 1 (GPIO 2) | `.../v3/set` & `.../v3/state` |
| `V4` | Độ sáng LED 2 PWM (`0–100%`) | LED 2 (GPIO 4) | `.../v4/set` & `.../v4/state` |
| `V5` | Trạng thái kết nối | Heartbeat | `.../v5` & `.../telemetry` |

---

## 4. Ghi chú nhanh cho Bài 2 & Bài 3 Về nhà
- **Bài 2 Về nhà (Push Notification về điện thoại):** Cài app **ntfy** trên Android/iOS → bấm **`+`** → đăng ký topic `iot_lab7_smart_env_alert`. Khi nhiệt độ > 35°C, điện thoại nhận thông báo đẩy tức thì, Gauge đổi đỏ và Event Log ghi lịch sử.
- **Bài 3 Về nhà (Phân quyền đa người dùng):**
  - Tài khoản Admin: **`admin` / `admin123`** (toàn quyền xem, điều khiển và tạo user phụ).
  - Tài khoản Read-only: **`viewer` / `viewer123`** (chỉ xem cảm biến, khóa toàn bộ nút điều khiển ở cả giao diện lẫn backend).
