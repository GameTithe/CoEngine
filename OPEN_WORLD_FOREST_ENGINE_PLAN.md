# Open World Forest Engine Development Plan

## 목표

붉은사막처럼 화면에 광활한 숲과 지형을 잘 렌더링하는 Vulkan 기반 자체 엔진 데모를 만든다.

이 프로젝트는 실제 게임 출시용이 아니라 학습 및 취업 포트폴리오용이다. 따라서 게임플레이, 네트워크, 퀘스트, 세이브, 툴체인 전체를 만들기보다 렌더링 엔진의 핵심 기술을 깊게 보여주는 데 집중한다.

## 최종 결과물

- 자유 비행 카메라로 넓은 숲을 탐색할 수 있는 데모
- 1km 이상으로 보이는 지형과 원거리 숲 실루엣
- 수만 개 이상의 나무/풀/바위 인스턴스 렌더링
- 거리 기반 LOD와 원거리 tree imposter
- 태양광, 하늘, 안개, 그림자, 색보정으로 완성된 장면
- 성능 디버그 UI: FPS, draw call, visible instance, culled instance, LOD count
- 포트폴리오 README, 기술 설명 문서, 짧은 시연 영상

## 개발 범위

### 필수 구현

- Terrain chunk system
- Terrain LOD
- Object placement system
- Grass/tree instancing
- CPU frustum culling
- GPU frustum culling 또는 compute culling
- Indirect draw
- Tree mesh LOD
- Billboard 또는 3D imposter
- Cascaded shadow maps
- Fog / aerial perspective
- Day-night lighting control
- Tone mapping / color grading
- Debug visualization UI

### 선택 구현

- SSAO 또는 GTAO
- Screen-space GI approximation
- SDF 기반 원거리 terrain/tree occlusion 보조
- Wind animation
- Terrain texture splatting
- Async loading 흉내
- GPU timing profiler
- Mesh shader 기반 imposter 또는 culling

### 제외 범위

- 상용 수준 ray traced GI
- ReSTIR GI
- surfel radiance cache 전체 구현
- DLSS/FSR 상용 업스케일러 통합
- 물리, 전투, AI, 퀘스트, 네트워크
- 완전한 에디터 제작

## 예상 기간

주 15~20시간 기준으로 약 7~9개월을 예상한다.

주 30~40시간 기준으로는 약 4~6개월까지 줄일 수 있다.

Vulkan과 렌더링 최적화를 병행해서 더 깊게 파면 10~12개월까지 늘어날 수 있다.

## 전체 일정표

| 단계 | 기간 | 목표 | 결과물 |
|---|---:|---|---|
| 1 | 1~2주 | 프로젝트 구조 정리 | OpenWorldForest 데모 엔트리, 기본 카메라, 기본 UI |
| 2 | 3~5주 | 지형 렌더링 | heightmap/procedural terrain chunk 렌더링 |
| 3 | 6~8주 | 지형 LOD | 거리 기반 terrain LOD, chunk culling |
| 4 | 9~11주 | 식생 배치 | 나무/풀/바위 placement data 생성 |
| 5 | 12~14주 | 인스턴싱 | 수천~수만 개 식생 instance 렌더링 |
| 6 | 15~17주 | culling 최적화 | CPU frustum culling, visible count UI |
| 7 | 18~20주 | GPU culling | compute culling, indirect draw |
| 8 | 21~23주 | LOD 시스템 | tree mesh LOD, grass distance fade |
| 9 | 24~26주 | 원거리 숲 표현 | billboard 또는 3D imposter |
| 10 | 27~29주 | 그림자 개선 | cascaded shadow maps, shadow debug view |
| 11 | 30~32주 | 대기 표현 | fog, aerial perspective, day-night cycle |
| 12 | 33~35주 | 후처리 완성 | tone mapping, color grading, vignette, exposure |
| 13 | 36~38주 | 성능 최적화 | GPU timing, draw call 최적화, LOD 튜닝 |
| 14 | 39~40주 | 포트폴리오 마감 | README, 기술 문서, 영상, 스크린샷 |

## 월별 마일스톤

| 월 | 목표 | 완료 기준 |
|---|---|---|
| 1개월차 | 엔진 데모 뼈대와 terrain 시작 | 새 데모 실행, 카메라 이동, 기본 지형 출력 |
| 2개월차 | 넓은 terrain 구축 | 여러 chunk가 보이고 LOD가 동작 |
| 3개월차 | 숲 배치와 인스턴싱 | 나무/풀이 대량으로 렌더링 |
| 4개월차 | culling과 indirect draw | 카메라 밖 오브젝트 제거, GPU 기반 draw 준비 |
| 5개월차 | LOD와 imposter | 원거리 숲이 가볍게 유지되고 pop-in 감소 |
| 6개월차 | 그림자와 분위기 | CSM, 안개, 하늘, 시간대 변화 적용 |
| 7개월차 | 최적화와 디버그 UI | 성능 지표와 debug view 제공 |
| 8개월차 | 포트폴리오 완성 | 문서, 영상, 스크린샷 정리 |
| 9개월차 | 고급 기능 보강 | SSAO/GI 근사/SDF 중 1~2개 추가 |

## 단계별 세부 계획

### 1단계: OpenWorldForest 데모 분리

기간: 1~2주

할 일:
- 기존 Application/Renderer 흐름에서 OpenWorldForest 전용 실행 파일 추가
- 카메라 속도, far plane, debug UI를 오픈월드용으로 조정
- 현재 렌더링 패스 구조를 문서화

완료 기준:
- 새 예제가 독립 실행된다.
- 카메라로 넓은 공간을 움직일 수 있다.
- FPS와 카메라 좌표가 UI에 표시된다.

### 2단계: Terrain chunk system

기간: 3~5주

할 일:
- heightmap 또는 procedural noise 기반 terrain 생성
- terrain vertex/index buffer 생성
- chunk 단위 bounding box 생성
- terrain material 적용

완료 기준:
- 최소 2km x 2km 크기의 지형이 보인다.
- chunk 단위로 렌더링된다.
- 카메라 밖 chunk를 제거할 수 있다.

### 3단계: Terrain LOD

기간: 6~8주

할 일:
- 거리별 terrain mesh 해상도 구성
- chunk LOD 선택
- LOD 경계 seam 처리
- wireframe/debug color 모드 추가

완료 기준:
- 가까운 지형은 고해상도, 먼 지형은 저해상도로 보인다.
- LOD 전환이 심하게 튀지 않는다.
- terrain triangle count가 UI에 표시된다.

### 4단계: 식생 배치 시스템

기간: 9~11주

할 일:
- 나무, 풀, 바위 placement data 생성
- slope, height, noise, biome mask 기반 배치
- placement seed 고정
- chunk별 instance list 구성

완료 기준:
- 매 실행마다 같은 숲 배치가 재현된다.
- 지형 경사와 높이에 따라 식생 분포가 달라진다.
- chunk 단위로 instance 수를 확인할 수 있다.

### 5단계: 대량 인스턴싱

기간: 12~14주

할 일:
- instance transform buffer 구성
- tree/grass/rock instanced draw 구현
- material variation, scale variation, rotation variation 적용
- grass alpha discard 또는 alpha-to-coverage 검토

완료 기준:
- 수만 개 이상의 식생 오브젝트가 렌더링된다.
- draw call이 instance batching으로 줄어든다.
- 숲의 밀도와 랜덤성이 자연스럽게 보인다.

### 6단계: Culling 최적화

기간: 15~17주

할 일:
- chunk frustum culling
- instance bounding sphere culling
- distance culling
- CPU culling 결과를 debug UI에 표시

완료 기준:
- 카메라 밖 오브젝트가 렌더링되지 않는다.
- visible/cull count가 UI에 표시된다.
- 같은 장면에서 culling 전후 성능 차이를 보여줄 수 있다.

### 7단계: GPU culling + indirect draw

기간: 18~20주

할 일:
- instance data를 SSBO로 이전
- compute shader로 visible instance list 생성
- indirect draw command buffer 생성
- GPU culling debug view 추가

완료 기준:
- CPU가 모든 instance를 매 프레임 직접 필터링하지 않는다.
- GPU visible list 기반으로 draw indirect가 동작한다.
- 포트폴리오에서 GPU-driven rendering 항목으로 설명 가능하다.

### 8단계: LOD와 imposter

기간: 21~26주

할 일:
- tree mesh LOD 0/1/2 구성
- grass distance fade 구현
- billboard tree 구현
- 가능하면 8x8 방향 기반 3D imposter atlas 생성
- LOD별 색상 debug mode 추가

완료 기준:
- 가까운 나무는 mesh, 먼 나무는 imposter로 보인다.
- 원거리 숲 실루엣이 유지된다.
- LOD 전환으로 인한 pop-in이 줄어든다.

### 9단계: Shadow system 개선

기간: 27~29주

할 일:
- cascaded shadow maps 구현
- near/far cascade split 조정
- terrain/tree shadow caster 분리
- shadow cascade debug view 추가

완료 기준:
- 근거리 그림자가 선명하다.
- 원거리 숲과 지형도 큰 그림자 흐름을 유지한다.
- shadow acne/peter panning이 심하지 않다.

### 10단계: 대기와 조명

기간: 30~32주

할 일:
- sun direction, sun color, sky color 조정
- exponential fog 구현
- aerial perspective 적용
- day-night cycle 추가
- 노을/아침/낮 프리셋 구성

완료 기준:
- 숲의 원근감이 안개와 색 변화로 강화된다.
- 시간대 변화가 시각적으로 명확하다.
- 스크린샷용 장면이 나온다.

### 11단계: 후처리와 화면 완성도

기간: 33~35주

할 일:
- exposure 조정
- ACES tone mapping 튜닝
- color grading preset 추가
- vignette, contrast, saturation 조정
- SSAO 또는 GTAO 추가 검토

완료 기준:
- raw 렌더링보다 훨씬 완성된 화면을 만든다.
- debug UI에서 후처리 on/off 비교가 가능하다.
- 포트폴리오 영상에 쓸 만한 색감이 나온다.

### 12단계: 최적화와 포트폴리오 정리

기간: 36~40주

할 일:
- GPU timestamp profiler 추가
- pass별 frame time 측정
- draw call, triangle count, instance count 표시
- README 작성
- 기술 블로그 형식 문서 작성
- 1~2분 시연 영상 녹화

완료 기준:
- 성능 수치를 근거로 최적화를 설명할 수 있다.
- 영상과 문서만 봐도 프로젝트의 기술 포인트가 드러난다.
- 면접에서 구현 방식, 한계, 개선 방향을 설명할 수 있다.

## 포트폴리오에서 강조할 기술 포인트

- Vulkan dynamic rendering 기반 자체 렌더러
- GPU-friendly resource/descriptor 구조
- terrain chunk LOD
- 대량 식생 instancing
- frustum/distance culling
- compute shader 기반 GPU culling
- indirect draw
- tree LOD와 imposter
- cascaded shadow maps
- fog/aerial perspective
- 성능 분석 UI

## 최소 완성 버전

시간이 부족하면 다음까지만 완성해도 포트폴리오로 의미가 있다.

- 넓은 terrain
- 대량 tree/grass instancing
- CPU culling
- tree LOD
- billboard imposter
- CSM
- fog와 color grading
- 성능 UI
- README와 영상

예상 기간: 주 15~20시간 기준 4~5개월

## 권장 완성 버전

취업 포트폴리오로 가장 균형이 좋은 버전이다.

- 최소 완성 버전 전체
- GPU culling
- indirect draw
- 3D imposter
- SSAO/GTAO
- day-night cycle
- GPU timing profiler

예상 기간: 주 15~20시간 기준 7~9개월

## 고급 확장 버전

시간이 더 있을 때 도전한다.

- SDF 기반 원거리 표현
- screen-space GI approximation
- mesh shader culling
- procedural biome system
- streaming system
- wind simulation 고도화

예상 기간: 주 15~20시간 기준 10~12개월 이상

## 리스크

- 식생 asset 품질이 낮으면 엔진 구현이 좋아도 화면이 빈약해 보일 수 있다.
- imposter와 LOD 전환은 구현보다 튜닝 시간이 오래 걸릴 수 있다.
- CSM은 shadow acne, shimmering, cascade transition 문제가 생기기 쉽다.
- GPU culling과 indirect draw는 디버깅 난도가 높다.
- scope가 커지면 완성도가 떨어질 수 있으므로 최소 완성 버전을 먼저 끝내야 한다.

## 개발 우선순위

1. terrain
2. tree/grass instancing
3. culling
4. LOD/imposter
5. shadow
6. fog/lighting
7. post-processing
8. profiling
9. documentation

## 최종 판단

이 프로젝트의 핵심은 “붉은사막을 복제한다”가 아니라 “붉은사막 같은 오픈월드 숲 렌더링에 필요한 기술을 작게 재현한다”이다.

취업 포트폴리오에서는 기능 개수보다 다음이 더 중요하다.

- 왜 이 구조를 선택했는지 설명할 수 있는가
- CPU/GPU 병목을 측정했는가
- 대량 오브젝트를 어떻게 줄였는가
- LOD와 imposter가 실제로 성능에 기여했는가
- 최종 화면이 보기 좋은가

따라서 7~9개월 계획으로 권장 완성 버전을 목표로 삼고, 4~5개월 안에 최소 완성 버전을 먼저 끝내는 방식이 가장 현실적이다.
