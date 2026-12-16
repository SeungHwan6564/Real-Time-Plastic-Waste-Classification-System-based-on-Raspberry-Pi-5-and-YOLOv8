# Real-Time Plastic Waste Classification System based on Raspberry Pi 5 and YOLOv8

**라즈베리파이 5와 YOLOv8에 기반한 실시간 플라스틱 폐기물 분류시스템**  
남서울대학교 전자공학과 캡스톤디자인 · 4인 졸업작품 · 2026.03.02 ~ 2026.06.02

플라스틱을 한 개씩 투입하면 Raspberry Pi 5가 카메라 영상에서 재질을 판별하고, Arduino UNO가 서보모터를 움직여 **PET·PE·PP·PS**를 네 개의 수거함으로 보냅니다.

외형이 비슷한 PP와 PS를 구분하기 위해 YOLOv8의 예측 신뢰도가 낮을 때 영상의 명도와 표준편차를 함께 보는 **HPCA(Hybrid Plastic Classification Algorithm)**를 설계했습니다. 외부 조명을 차단하고 물체를 중앙에 놓은 실험에서 PP의 분류 정확도는 **72.7%에서 96.2%**로 높아졌습니다.

<table>
<tr><th>CAD 설계</th><th>제작한 분류 장치</th></tr>
<tr><td align="center" width="50%"><img src="docs/images/cad.png" height="220" alt="상부 투입부와 분기판, 네 개의 수거함을 표현한 CAD 모델"></td><td align="center" width="50%"><img src="docs/images/prototype.png" height="220" alt="검은색 차광 구조와 하단 수거함을 갖춘 실제 분류 장치"></td></tr>
</table>

## 담당 역할

하드웨어 설계와 YOLOv8 객체 탐지 모델 학습을 주로 맡았습니다. CAD로 분류 장치의 구조를 설계하고, Google Colab에서 PET·PE·PP·PS 네 가지 재질을 구분하는 모델을 학습했습니다. 팀원들과 시스템을 통합하는 과정에서 코드 수정도 보조했습니다.

## 분류 과정

1. **촬영** — 외부 빛을 차단한 투입부에서 LED로 물체를 비추고 Picamera2로 640×480 영상을 받습니다.
2. **검출** — YOLOv8n으로 물체를 찾고 검출 상자 중앙의 가로·세로 50% 영역에서 명도와 표준편차를 계산합니다.
3. **판정** — 화면의 게이지가 차면 현재 검출의 신뢰도와 최근 최대 15개 측정값의 평균으로 재질을 결정합니다.
4. **배출** — Raspberry Pi가 재질별 문자 한 개를 USB 시리얼로 보냅니다. Arduino는 분기판의 방향을 잡고 투입부를 열어 물체를 배출한 다음 초기 위치로 돌아갑니다.

## HPCA로 보완한 부분

투명한 PET는 검은 배경이 비쳐 명도가 낮게 나타났습니다. PP와 PS는 평균 밝기만으로 구분하기 어려워 물체 표면의 밝기가 얼마나 고르게 분포하는지 나타내는 **회색조 픽셀값의 표준편차**를 추가로 사용했습니다.

<table>
<tr><td width="40%" align="center"><img src="docs/images/hpca.png" width="290" alt="YOLO 신뢰도, 명도, 표준편차 순으로 재질을 판별하는 HPCA 설계 순서도"></td>
<td valign="top">

**실행 코드의 판정 순서**

1. 신뢰도가 70% 이상이면 YOLO의 예측을 채택합니다.
2. 50% 이상 70% 미만에서 평균 명도 B가 155 이하면 PET로 판정합니다.
3. B가 155를 넘고 후보가 PP 또는 PS이면 표준편차가 15.5를 초과할 때 PP, 그 외에는 PS로 판정합니다.
4. 같은 밝기 조건에서 PE는 그대로 유지합니다. PET 후보는 판정을 보류하고 모터 명령을 보내지 않습니다.

</td></tr>
</table>

설계 순서도는 주요 분기만 보여 줍니다. 표준편차가 정확히 15.5인 경우 순서도는 PP, [실행 코드](raspberry_pi/hpca.py)는 PS로 처리합니다. 검출 신뢰도 50% 미만은 앞 단계에서 제외합니다.

## 실험 결과

외부 조명을 차단한 약 27 lux 환경에서 물체를 카메라 시야 중앙에 놓고 비교했습니다. 아래 수치는 졸업작품 연구 원고의 표 5에 기록한 재질별 분류 정확도입니다.

| 재질 | YOLOv8 단독 | HPCA 적용 | 변화 |
| --- | ---: | ---: | ---: |
| PET | 95.0% | 96.0% | +1.0%p |
| PE | 78.6% | 78.6% | 0.0%p |
| PP | 72.7% | **96.2%** | **+23.5%p** |
| PS | 75.0% | **84.6%** | **+9.6%p** |

연구 원고에서 보고한 평균 분류 정확도는 **88.8%**입니다. PP와 PS에서 개선 폭이 컸고, PE는 별도의 표준편차 기준을 적용하지 않아 정확도가 같았습니다. 조명과 배경이 달라지면 두 임계값을 다시 검토해야 합니다.

## 코드와 실행 방법

| 파일 | 역할 |
| --- | --- |
| [lastfile.py](raspberry_pi/lastfile.py) | 카메라 입력, YOLO 추론, 특징 추출, 화면 표시, 시리얼 전송 |
| [hpca.py](raspberry_pi/hpca.py) | 원본 실행 코드에서 분리한 재질 판정 함수 |
| [lastmain.ino](arduino/lastmain/lastmain.ino) | Arduino UNO의 명령 수신과 서보모터 4개 제어 |
| [bestlast.pt](models/bestlast.pt) | Google Colab에서 학습한 YOLOv8n 가중치 |
| [test_hpca.py](tests/test_hpca.py) | 신뢰도, 명도, 표준편차 경계와 판정 보류 테스트 |

[학습 조건과 장치 설정, 실행 방법 보기](docs/setup.md)
