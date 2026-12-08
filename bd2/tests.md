# Туршилтын төлөвлөгөө

Доорх нь эхний өгөгдөлд тулгуурласан давтаж ажиллуулах тохиолдлууд. Ажиллуулсны дараа бодит үр дүн, огноо, PASS/FAIL-ийг нэмж тэмдэглэнэ; төлөвлөгөөг амжилттай ажиллуулсан гэж энд тэмдэглээгүй.

Ажиллуулах команд: `gcc -std=c11 -Wall -Wextra -pedantic main.c -o cars && ./cars`

| № | Шалгах зүйл | Оролт / үйлдэл | Хүлээгдэх үр дүн |
|---|---|---|---|
| 1 | Машин нэмэх | `5678УБА`, нэр, марк оруулаад жагсаалт харах | Шинэ машин 0 зөрчилтэй харагдана |
| 2 | Өдрийн шүүлт (тэгш) | 4-р гараг сонгох | Жишээний `1234УБА` гарна; сондгой дугаартай машин гарахгүй |
| 3 | Өдрийн шүүлт (сондгой) | 3-р гараг сонгох | Жишээний `9876УББ` гарахгүй; `3457УБВ` гарна |
| 4 | Хайлтад байхгүй дугаар | `0000УБХ` хайх | “Машин олдсонгүй.” гэж харуулна, программ үргэлжилнэ |
| 5 | Буруу оролт | Цэсэнд `abc`, дараа нь `8`; гарагт `0`, дараа нь `2` оруулах | Хязгаараас гадуурх утгыг дахин асууж, унахгүй |
| 6 | Хадгалж дахин нээх | Машин нэмээд 7-г сонго; программыг дахин ажиллуулж жагсаалт харах | Шинээр нэмсэн бичлэг `data/cars.txt`-ээс ачаалагдана |

## Бодит ажиллуулалтын тэмдэглэл

| № | Үр дүн (PASS/FAIL) | Ажиллуулсан огноо | Тэмдэглэл |
|---|---|---|---|
| 1 | pass |2026.12.8 | mashin burtgelee gej garj irsen tegeed urgeljilj bsn |
| 2 | pass |2026.12.8 | tuhain udur yvah bolmjtoi 3 mashinii dugaar, ezemshigchiin nerte 7 honogoos heden udur yvah ni haragdaj bn tgd urgeljilj bsn|
| 3 | pass|2026.12.8 | tuhain udur yvah bolmjtoi 1 mashinii dugaar, ezemshigchiin nerte 7 honogoos heden udur yvah ni haragdaj bn tgd urgeljilj bsn|
| 4 | pass |2026.12.8 | mashin oldsongui gej haragdaj bn tgd urgeljilj bsn |
| 5 | pass | 2026.12.8  | dahin asuuj unahguigeer heviin urgeljilj bn|
| 6 | pass | 2026.12.8  | hadgalagdsan bn |

