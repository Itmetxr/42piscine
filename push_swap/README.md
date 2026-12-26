# Push_swap — Mandatory

## Description
โปรแกรมรับจำนวนเต็มที่ไม่ซ้ำกัน แล้วพิมพ์คำสั่ง Push_swap เพื่อเรียง Stack A จากน้อยไปมาก โดยใช้ Stack B เป็นพื้นที่พัก

## Compile
```sh
make
```

## Run
```sh
./push_swap 3 2 1
./push_swap --simple 5 4 3 2 1
./push_swap --medium 4 67 3 87 23
./push_swap --complex 4 67 3 87 23
./push_swap --adaptive 4 67 3 87 23
./push_swap --bench 4 67 3 87 23
```

รับทั้ง argument หลายตัวและ argument แบบข้อความเดียว เช่น `./push_swap "3 2 1"`.

## Strategies
- Simple: เลือกค่าน้อยสุดจาก A แล้วหมุนขึ้น/ลงให้อยู่บนสุด ก่อนส่งไป B จนเหลือไม่เกินสามตัว เรียงสามตัวและส่งกลับ
- Medium: แบ่ง rank เป็นช่วงประมาณ sqrt(n) ช่วง ส่งสมาชิกแต่ละช่วงไป B แล้วดึงค่าสูงสุดกลับ A
- Complex: LSD binary radix sort บน rank ที่ถูกแปลงเป็น 0..n-1 ใช้จำนวนรอบตามจำนวนบิต
- Adaptive: disorder < 0.20 เลือก Simple, 0.20 ถึงต่ำกว่า 0.50 เลือก Medium, ตั้งแต่ 0.50 เลือก Complex

## Important complexity note
Complex (binary radix) มีขอบเขตจำนวน Push_swap operations เป็น O(n log n). Simple เป็น O(n^2). Medium ใช้ chunk/range partitioning แต่ขั้นตอนเลือกค่าสูงสุดจาก B อาจใช้ O(n^2) operations ในกรณีเลวร้าย ดังนั้นโค้ดตัวอย่างนี้ยังไม่ใช่หลักฐานว่า Medium ผ่านข้อกำหนด O(n sqrt(n)) ใน subject. ต้องปรับปรุงและวิเคราะห์ upper bound ของการคืนสมาชิกจาก B ก่อนส่งประเมินจริง.

## Benchmark
`--bench` ส่ง disorder, strategy, complexity label และจำนวนแต่ละ operation ไป stderr; operations ยังคงอยู่ stdout.

## Limitations / learning note
โค้ดนี้เป็น starter implementation เพื่อศึกษา parser, stack operations, disorder, strategy selection และ radix. ควรอ่านและทดสอบทุกฟังก์ชันด้วยตนเอง รวมถึง peer review ตามข้อกำหนดของโปรเจกต์. README ฉบับส่งจริงต้องใส่ login ของสมาชิกทั้งสองคนและแยก contribution ให้ชัดเจน.
