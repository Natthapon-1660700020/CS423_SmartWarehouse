# 📦 Smart Warehouse Inventory System (CS423 IoT Project)

---

## 🚀 วิธีการติดตั้งและทดสอบระบบ (Installation & Usage)

### ส่วนที่ 1: การจำลองฮาร์ดแวร์ (Hardware Simulation)
1. ติดตั้ง [Visual Studio Code](https://code.visualstudio.com/) และ Extensions: **PlatformIO IDE** และ **Wokwi Simulator**
2. เปิดโฟลเดอร์ `hardware/SmartWarehouse/` ด้วย VS Code
3. กดปุ่ม `Build` (เครื่องหมาย ✔️ ด้านล่างซ้าย) เพื่อให้ PlatformIO โหลดไลบรารีที่จำเป็น (เช่น `HX711`, `Adafruit SSD1306`, `PubSubClient`)
4. กด `F1` แล้วพิมพ์คำสั่ง `Wokwi: Start Simulator` เพื่อรันการจำลอง

### ส่วนที่ 2: การเปิดหน้า Dashboard (Node-RED)
1. ติดตั้ง [Node.js](https://nodejs.org/) และ [Node-RED](https://nodered.org/) ลงในเครื่อง
2. เปิด Command Prompt หรือ Terminal แล้วพิมพ์คำสั่ง `node-red` เพื่อรันเซิร์ฟเวอร์
3. เปิด Web Browser เข้าไปที่ `http://localhost:1880`
4. ทำการติดตั้ง Palette ที่ชื่อว่า `node-red-dashboard` (หากยังไม่ได้ติดตั้ง)
5. ไปที่เมนูขวาบน เลือก **Import** แล้วเลือกไฟล์ `platform/flows.json` ที่อยู่ใน Repository นี้
6. กดปุ่ม **Deploy** สีแดงมุมขวาบน
7. ดูหน้า Dashboard ของคลังสินค้าได้ที่: `http://localhost:1880/ui`

### ส่วนที่ 3: การทดสอบระบบ (Testing)
1. ในหน้าต่าง Wokwi ให้ลองคลิกที่เซ็นเซอร์ Load Cell (HX711) และเลื่อน Slider ปรับน้ำหนัก
2. สังเกตหน้าจอ OLED จะแสดงค่าน้ำหนักที่เปลี่ยนไป
3. เปิดหน้า Dashboard ควบคู่กัน จะเห็นเข็มหน้าปัดและตัวเลขจำนวนสินค้าอัปเดตแบบ Real-time
4. **ทดสอบ AI Alert:** เมื่อเลื่อนน้ำหนักลดลงจนจำนวนสินค้าต่ำกว่า 20 ชิ้น จะมีข้อความแจ้งเตือนอัจฉริยะ (Smart Alert) เด้งปรากฏขึ้นบนหน้า Dashboard ทันที