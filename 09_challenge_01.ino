// Arduino pin assignment
#define PIN_LED  9
#define PIN_TRIG 12
#define PIN_ECHO 13

// configurable parameters
#define SND_VEL 346.0     // sound velocity at 24 celsius degree (unit: m/sec)
#define INTERVAL 25       // sampling interval (unit: msec)
#define PULSE_DURATION 10 // ultra-sound Pulse Duration (unit: usec)
#define _DIST_MIN 100     // minimum distance to be measured (unit: mm)
#define _DIST_MAX 300     // maximum distance to be measured (unit: mm)

#define TIMEOUT ((INTERVAL / 2) * 1000.0) // maximum echo waiting time (unit: usec)
#define SCALE (0.001 * 0.5 * SND_VEL)     // coefficent to convert duration to distance

// ================== Median Filter ==================
#define N 30   // N=3, 10, 30 바꿔가며 실험
float samples[N];
int sample_count = 0;

void addSample(float val) {
  if (sample_count < N) {
    samples[sample_count++] = val;
  } else {
    for (int i = 1; i < N; i++) {
      samples[i-1] = samples[i];
    }
    samples[N-1] = val;
  }
}

float getMedian() {
  float temp[N];
  int size = sample_count < N ? sample_count : N;
  for (int i=0; i<size; i++) temp[i]=samples[i];

  // 정렬
  for (int i=0; i<size-1; i++) {
    for (int j=i+1; j<size; j++) {
      if (temp[i] > temp[j]) {
        float t=temp[i]; temp[i]=temp[j]; temp[j]=t;
      }
    }
  }

  if (size % 2 == 1) {
    return temp[size/2];
  } else {
    return (temp[size/2 - 1] + temp[size/2]) / 2.0;
  }
}
// =============================================================

// global variables
unsigned long last_sampling_time;   // unit: msec

void setup() {
  pinMode(PIN_LED,OUTPUT);
  pinMode(PIN_TRIG,OUTPUT);
  pinMode(PIN_ECHO,INPUT);
  digitalWrite(PIN_TRIG, LOW);
  last_sampling_time = millis();

  Serial.begin(57600);
}

void loop() {
  float dist_raw, dist_median;

  if (millis() < last_sampling_time + INTERVAL)
    return;

  // 1) raw 값 읽기
  dist_raw = USS_measure(PIN_TRIG,PIN_ECHO);

  // 2) 샘플 추가 + median 계산
  addSample(dist_raw);
  dist_median = getMedian();

  // 3) 시리얼 플로터 출력 (과제 형식 맞춤)
  Serial.print("Min:");   Serial.print(_DIST_MIN);
  Serial.print(",raw:");  Serial.print(dist_raw);
  Serial.print(",median:"); Serial.print(dist_median);
  Serial.print(",Max:");  Serial.print(_DIST_MAX);
  Serial.println("");

  last_sampling_time += INTERVAL;
}

// get a distance reading from USS. return value is in millimeter.
float USS_measure(int TRIG, int ECHO)
{
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(PULSE_DURATION);
  digitalWrite(TRIG, LOW);

  return pulseIn(ECHO, HIGH, TIMEOUT) * SCALE; // unit: mm
}
