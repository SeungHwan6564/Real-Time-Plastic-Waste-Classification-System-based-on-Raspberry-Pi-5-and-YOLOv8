"""졸업작품의 재질 판정 규칙. 카메라와 시리얼 장치 없이 테스트할 수 있다."""


def classify(label, confidence_pct, brightness, std):
    """YOLO 검출 결과 한 건과 누적 영상 특징을 입력받는다. 신뢰도 단위는 %."""
    label = label.upper()
    if confidence_pct >= 70:
        return label
    if brightness <= 155:
        return "PET"
    if confidence_pct >= 50:
        if label in ("PP", "PS"):
            return "PS" if std <= 15.5 else "PP"
        if label == "PE":
            return "PE"
    return "Unknown"
