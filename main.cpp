#include <GL/glew.h>
#include <GL/glut.h>
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <deque>
#include <iomanip>
#include <iostream>
#include <list>
#include <mmsystem.h>
#include <sstream>
#include <string>
#include <vector>
#include <windows.h>


#pragma comment(lib, "winmm.lib")

using namespace std;

// ==================================================================================
//                                  AUDIO SYSTEM
// ==================================================================================
struct WavHeader {
  char riff[4] = {'R', 'I', 'F', 'F'};
  int overallSize;
  char wave[4] = {'W', 'A', 'V', 'E'};
  char fmt[4] = {'f', 'm', 't', ' '};
  int fmtLength = 16;
  short formatType = 1;
  short channels = 1;
  int sampleRate = 44100;
  int byteRate = 44100 * 1 * 2;
  short blockAlign = 2;
  short bitsPerSample = 16;
  char data[4] = {'d', 'a', 't', 'a'};
  int dataSize;
};

void playSound(int type) {
  vector<short> samples;
  int sampleRate = 44100;
  int durationMs = 150;
  if (type == 1)
    durationMs = 100;
  if (type == 3)
    durationMs = 250;
  if (type == 4)
    durationMs = 50; // Sort Compare
  if (type == 5)
    durationMs = 80; // Sort Swap

  int numSamples = sampleRate * durationMs / 1000;

  for (int i = 0; i < numSamples; ++i) {
    double t = (double)i / sampleRate;
    double freq = 440.0;
    double amp = 1.0 - (double)i / numSamples;

    if (type == 0)
      freq = 440.0 + 440.0 * t;
    else if (type == 1)
      freq = 220.0 + 100.0 * sin(t * 50.0);
    else if (type == 2)
      freq = 300.0 - 200.0 * t;
    else if (type == 3)
      freq = 880.0;
    else if (type == 4)
      freq = 600.0; // Tick
    else if (type == 5)
      freq = 300.0 + 300.0 * t; // Whoosh

    short val = (short)(30000.0 * amp * sin(2.0 * 3.14159 * freq * t));
    samples.push_back(val);
  }

  WavHeader header;
  header.dataSize = samples.size() * 2;
  header.overallSize = header.dataSize + 36;

  string wavData;
  wavData.resize(sizeof(WavHeader) + header.dataSize);
  memcpy(&wavData[0], &header, sizeof(WavHeader));
  memcpy(&wavData[sizeof(WavHeader)], samples.data(), header.dataSize);

  PlaySound((LPCSTR)wavData.c_str(), NULL, SND_MEMORY | SND_ASYNC);
}

// ==================================================================================
//                                  GRAPHICS & MATH
// ==================================================================================
struct Vec2 {
  float x, y;
  Vec2(float a = 0, float b = 0) : x(a), y(b) {}
  Vec2 operator+(const Vec2 &v) const { return Vec2(x + v.x, y + v.y); }
  Vec2 operator-(const Vec2 &v) const { return Vec2(x - v.x, y - v.y); }
  Vec2 operator*(float s) const { return Vec2(x * s, y * s); }
  float dist(const Vec2 &v) const {
    return sqrtf(powf(x - v.x, 2) + powf(y - v.y, 2));
  }
};

Vec2 lerp(Vec2 a, Vec2 b, float t) { return a + (b - a) * t; }

void drawRect(float x, float y, float w, float h, float r, float g, float b,
              bool filled = true) {
  glColor3f(r, g, b);
  if (filled)
    glBegin(GL_QUADS);
  else
    glBegin(GL_LINE_LOOP);
  glVertex2f(x, y);
  glVertex2f(x + w, y);
  glVertex2f(x + w, y + h);
  glVertex2f(x, y + h);
  glEnd();
}

void drawText(float x, float y, string text,
              void *font = GLUT_BITMAP_HELVETICA_18, float r = 1, float g = 1,
              float b = 1) {
  glColor3f(r, g, b);
  glRasterPos2f(x, y);
  for (char c : text)
    glutBitmapCharacter(font, c);
}

void drawArrow(Vec2 start, Vec2 end, float r = 1, float g = 1, float b = 1) {
  glColor3f(r, g, b);
  glLineWidth(2.0f);
  glBegin(GL_LINES);
  glVertex2f(start.x, start.y);
  glVertex2f(end.x, end.y);
  glEnd();

  Vec2 dir = (end - start);
  float len = sqrt(dir.x * dir.x + dir.y * dir.y);
  if (len > 0)
    dir = dir * (1.0f / len);

  Vec2 right(-dir.y, dir.x);
  float headSize = 10.0f;
  Vec2 h1 = end - dir * headSize + right * (headSize * 0.5f);
  Vec2 h2 = end - dir * headSize - right * (headSize * 0.5f);

  glBegin(GL_TRIANGLES);
  glVertex2f(end.x, end.y);
  glVertex2f(h1.x, h1.y);
  glVertex2f(h2.x, h2.y);
  glEnd();
  glLineWidth(1.0f);
}

void drawCurvedArrow(Vec2 start, Vec2 end, float r = 1, float g = 1,
                     float b = 1) {
  glColor3f(r, g, b);
  glLineWidth(2.0f);
  glBegin(GL_LINE_STRIP);
  Vec2 mid = (start + end) * 0.5f;
  mid.y -= 100; // Curve down
  for (int i = 0; i <= 20; ++i) {
    float t = (float)i / 20.0f;
    float u = 1.0f - t;
    float x = u * u * start.x + 2 * u * t * mid.x + t * t * end.x;
    float y = u * u * start.y + 2 * u * t * mid.y + t * t * end.y;
    glVertex2f(x, y);
  }
  glEnd();

  // Arrowhead at end
  // Approximate direction at end
  float t = 0.95f;
  float u = 1.0f - t;
  float x1 = u * u * start.x + 2 * u * t * mid.x + t * t * end.x;
  float y1 = u * u * start.y + 2 * u * t * mid.y + t * t * end.y;
  Vec2 dir = (end - Vec2(x1, y1));
  float len = sqrt(dir.x * dir.x + dir.y * dir.y);
  if (len > 0)
    dir = dir * (1.0f / len);

  Vec2 right(-dir.y, dir.x);
  float headSize = 10.0f;
  Vec2 h1 = end - dir * headSize + right * (headSize * 0.5f);
  Vec2 h2 = end - dir * headSize - right * (headSize * 0.5f);

  glBegin(GL_TRIANGLES);
  glVertex2f(end.x, end.y);
  glVertex2f(h1.x, h1.y);
  glVertex2f(h2.x, h2.y);
  glEnd();
  glLineWidth(1.0f);
}

string toHex(int val) {
  stringstream ss;
  ss << "0x" << uppercase << hex << val;
  return ss.str();
}

// ==================================================================================
//                                  VISUAL NODES
// ==================================================================================
struct Node {
  int id;
  int value;
  Vec2 pos;
  Vec2 targetPos;
  float color[3];
  bool isHighlight;
  float highlightTime;

  Node *next = nullptr;
  Node *prev = nullptr;
  int priority = 0;

  Node(int v, Vec2 p) : value(v), pos(p), targetPos(p) {
    id = (rand() % 0xFFF) + 0x1000;
    color[0] = 0.2f;
    color[1] = 0.6f;
    color[2] = 1.0f;
    isHighlight = false;
    highlightTime = 0;
  }

  void update(float dt) {
    float speed = 5.0f * dt;
    pos = lerp(pos, targetPos, speed);
    if (pos.dist(targetPos) < 1.0f)
      pos = targetPos;

    if (isHighlight) {
      highlightTime -= dt;
      if (highlightTime <= 0) {
        isHighlight = false;
        color[0] = 0.2f;
        color[1] = 0.6f;
        color[2] = 1.0f;
      }
    }
  }

  void highlight(float r, float g, float b, float duration = 0.5f) {
    isHighlight = true;
    color[0] = r;
    color[1] = g;
    color[2] = b;
    highlightTime = duration;
  }

  void draw(float w = 50, float h = 50, bool showAddress = false) {
    drawRect(pos.x, pos.y, w, h, color[0], color[1], color[2], true);
    drawRect(pos.x, pos.y, w, h, 1, 1, 1, false);

    string s = to_string(value);
    if (priority > 0)
      s += "\nP:" + to_string(priority);

    float tw = s.length() * 9.0f;
    drawText(pos.x + w / 2 - tw / 2, pos.y + h / 2 - 5, s);

    if (showAddress) {
      drawText(pos.x, pos.y - 15, toHex(id), GLUT_BITMAP_HELVETICA_10, 0.7, 0.7,
               0.7);
    }
  }
};

// ==================================================================================
//                              DATA STRUCTURES
// ==================================================================================
class DataStructure {
public:
  virtual void insert(int val) = 0;
  virtual void insertAt(int idx, int val) { insert(val); }
  virtual void remove() = 0;
  virtual void removeAt(int idx) { remove(); }
  virtual void search(int val) = 0;
  virtual void update(float dt) = 0;
  virtual void draw() = 0;
  virtual string getName() = 0;
  virtual bool supportsRandomAccess() { return false; }
  virtual bool supportsSorting() { return false; }
  virtual void startSort(int type) {}
  virtual ~DataStructure() {}
};

// --------------------------- ARRAY ---------------------------
enum SortType { BUBBLE, SELECTION, INSERTION, MERGE, QUICK };
enum StepType { COMPARE, SWAP, SET };

struct SortStep {
  StepType type;
  int idx1;
  int idx2;
  int val; // For SET
};

class DS_Array : public DataStructure {
  vector<Node *> nodes;
  int capacity = 20;

  // Sorting State
  bool isSorting = false;
  vector<SortStep> sortSteps;
  float sortTimer = 0;
  float sortDelay = 0.1f; // 100ms
  int currentStep = 0;

public:
  string getName() override {
    if (isSorting)
      return "Array (Sorting...)";
    return "Array (Flexible Indexing)";
  }
  bool supportsRandomAccess() override { return true; }
  bool supportsSorting() override { return true; }

  void insert(int val) override { insertAt(nodes.size(), val); }

  void insertAt(int idx, int val) override {
    if (isSorting)
      return;
    if (idx < 0 || idx >= capacity)
      return;
    playSound(0);

    while (nodes.size() < idx) {
      Vec2 startPos(100 + nodes.size() * 60, 600);
      Node *n = new Node(0, startPos);
      n->color[0] = 0.5f;
      n->color[1] = 0.5f;
      n->color[2] = 0.5f;
      nodes.push_back(n);
    }

    Vec2 startPos(100 + idx * 60, 600);
    Node *n = new Node(val, startPos);
    nodes.insert(nodes.begin() + idx, n);

    if (nodes.size() > capacity) {
      delete nodes.back();
      nodes.pop_back();
    }

    recalcPositions();
  }

  void remove() override { removeAt(nodes.size() - 1); }

  void removeAt(int idx) override {
    if (isSorting)
      return;
    if (idx < 0 || idx >= nodes.size())
      return;
    playSound(2);
    delete nodes[idx];
    nodes.erase(nodes.begin() + idx);
    recalcPositions();
  }

  void recalcPositions() {
    for (int i = 0; i < nodes.size(); ++i) {
      nodes[i]->targetPos = Vec2(50 + i * 60, 300);
    }
  }

  void search(int val) override {
    if (isSorting)
      return;
    playSound(3);
    for (auto n : nodes) {
      if (n->value == val)
        n->highlight(0, 1, 0);
      else
        n->highlight(1, 0, 0);
    }
  }

  // --- SORTING LOGIC ---
  void startSort(int type) override {
    if (nodes.empty() || isSorting)
      return;
    isSorting = true;
    sortSteps.clear();
    currentStep = 0;

    // Create a temp vector of values to simulate sorting
    vector<int> vals;
    for (auto n : nodes)
      vals.push_back(n->value);

    if (type == 0)
      bubbleSort(vals);
    else if (type == 1)
      selectionSort(vals);
    else if (type == 2)
      insertionSort(vals);
    else if (type == 3)
      mergeSort(vals, 0, vals.size() - 1);
    else if (type == 4)
      quickSort(vals, 0, vals.size() - 1);
  }

  void bubbleSort(vector<int> &arr) {
    int n = arr.size();
    for (int i = 0; i < n - 1; i++) {
      for (int j = 0; j < n - i - 1; j++) {
        sortSteps.push_back({COMPARE, j, j + 1, 0});
        if (arr[j] > arr[j + 1]) {
          swap(arr[j], arr[j + 1]);
          sortSteps.push_back({SWAP, j, j + 1, 0});
        }
      }
    }
  }

  void selectionSort(vector<int> &arr) {
    int n = arr.size();
    for (int i = 0; i < n - 1; i++) {
      int min_idx = i;
      for (int j = i + 1; j < n; j++) {
        sortSteps.push_back({COMPARE, min_idx, j, 0});
        if (arr[j] < arr[min_idx])
          min_idx = j;
      }
      if (min_idx != i) {
        swap(arr[min_idx], arr[i]);
        sortSteps.push_back({SWAP, min_idx, i, 0});
      }
    }
  }

  void insertionSort(vector<int> &arr) {
    int n = arr.size();
    for (int i = 1; i < n; i++) {
      int key = arr[i];
      int j = i - 1;
      while (j >= 0 && arr[j] > key) {
        sortSteps.push_back({COMPARE, j, j + 1, 0}); // Visual compare
        arr[j + 1] = arr[j];
        sortSteps.push_back({SET, j + 1, 0, arr[j]}); // Move val
        j = j - 1;
      }
      arr[j + 1] = key;
      sortSteps.push_back({SET, j + 1, 0, key});
    }
  }

  void merge(vector<int> &arr, int l, int m, int r) {
    int n1 = m - l + 1;
    int n2 = r - m;
    vector<int> L(n1), R(n2);
    for (int i = 0; i < n1; i++)
      L[i] = arr[l + i];
    for (int j = 0; j < n2; j++)
      R[j] = arr[m + 1 + j];
    int i = 0, j = 0, k = l;
    while (i < n1 && j < n2) {
      sortSteps.push_back({COMPARE, l + i, m + 1 + j, 0}); // Approx visual
      if (L[i] <= R[j]) {
        arr[k] = L[i];
        sortSteps.push_back({SET, k, 0, L[i]});
        i++;
      } else {
        arr[k] = R[j];
        sortSteps.push_back({SET, k, 0, R[j]});
        j++;
      }
      k++;
    }
    while (i < n1) {
      arr[k] = L[i];
      sortSteps.push_back({SET, k, 0, L[i]});
      i++;
      k++;
    }
    while (j < n2) {
      arr[k] = R[j];
      sortSteps.push_back({SET, k, 0, R[j]});
      j++;
      k++;
    }
  }

  void mergeSort(vector<int> &arr, int l, int r) {
    if (l >= r)
      return;
    int m = l + (r - l) / 2;
    mergeSort(arr, l, m);
    mergeSort(arr, m + 1, r);
    merge(arr, l, m, r);
  }

  int partition(vector<int> &arr, int low, int high) {
    int pivot = arr[high];
    int i = (low - 1);
    for (int j = low; j <= high - 1; j++) {
      sortSteps.push_back({COMPARE, j, high, 0});
      if (arr[j] < pivot) {
        i++;
        swap(arr[i], arr[j]);
        sortSteps.push_back({SWAP, i, j, 0});
      }
    }
    swap(arr[i + 1], arr[high]);
    sortSteps.push_back({SWAP, i + 1, high, 0});
    return (i + 1);
  }

  void quickSort(vector<int> &arr, int low, int high) {
    if (low < high) {
      int pi = partition(arr, low, high);
      quickSort(arr, low, pi - 1);
      quickSort(arr, pi + 1, high);
    }
  }

  void update(float dt) override {
    for (auto n : nodes)
      n->update(dt);

    if (isSorting) {
      sortTimer += dt;
      if (sortTimer >= sortDelay) {
        sortTimer = 0;
        if (currentStep < sortSteps.size()) {
          SortStep s = sortSteps[currentStep];
          if (s.type == COMPARE) {
            playSound(4);
            nodes[s.idx1]->highlight(1, 1, 0, 0.2f); // Yellow
            nodes[s.idx2]->highlight(1, 1, 0, 0.2f);
          } else if (s.type == SWAP) {
            playSound(5);
            // Swap values visually
            int temp = nodes[s.idx1]->value;
            nodes[s.idx1]->value = nodes[s.idx2]->value;
            nodes[s.idx2]->value = temp;
            nodes[s.idx1]->highlight(0, 1, 0, 0.2f);
            nodes[s.idx2]->highlight(0, 1, 0, 0.2f);
          } else if (s.type == SET) {
            playSound(5);
            nodes[s.idx1]->value = s.val;
            nodes[s.idx1]->highlight(0, 1, 1, 0.2f); // Cyan
          }
          currentStep++;
        } else {
          isSorting = false;
        }
      }
    }
  }

  void draw() override {
    for (int i = 0; i < capacity; ++i) {
      drawRect(50 + i * 60, 300, 50, 50, 0.2f, 0.2f, 0.2f, false);
      drawText(50 + i * 60 + 20, 280, to_string(i));
    }
    for (auto n : nodes)
      n->draw(50, 50, false);
  }
};

// --------------------------- STACK ---------------------------
class DS_Stack : public DataStructure {
  vector<Node *> nodes;

public:
  string getName() override { return "Stack (LIFO)"; }

  void insert(int val) override {
    playSound(0);
    Vec2 startPos(600, 700);
    Node *n = new Node(val, startPos);
    n->targetPos = Vec2(600, 100 + nodes.size() * 55);
    nodes.push_back(n);
  }

  void remove() override {
    if (nodes.empty())
      return;
    playSound(2);
    delete nodes.back();
    nodes.pop_back();
  }

  void search(int val) override {
    playSound(3);
    for (auto n : nodes) {
      if (n->value == val)
        n->highlight(0, 1, 0);
      else
        n->highlight(1, 0, 0);
    }
  }

  void update(float dt) override {
    for (auto n : nodes)
      n->update(dt);
  }

  void draw() override {
    drawRect(590, 90, 70, 500, 0.5f, 0.5f, 0.5f, false);
    for (auto n : nodes)
      n->draw(50, 50, false);
  }
};

// --------------------------- QUEUE (SIMPLE) ---------------------------
class DS_Queue : public DataStructure {
  deque<Node *> nodes;

public:
  string getName() override { return "Queue (FIFO)"; }

  void insert(int val) override {
    playSound(0);
    Node *n = new Node(val, Vec2(100, 400));
    nodes.push_back(n);
    recalcPositions();
  }

  void remove() override {
    if (nodes.empty())
      return;
    playSound(2);
    delete nodes.front();
    nodes.pop_front();
    recalcPositions();
  }

  void recalcPositions() {
    for (int i = 0; i < nodes.size(); ++i) {
      nodes[i]->targetPos = Vec2(200 + i * 60, 300);
    }
  }

  void search(int val) override {
    playSound(3);
    for (auto n : nodes) {
      if (n->value == val)
        n->highlight(0, 1, 0);
      else
        n->highlight(1, 0, 0);
    }
  }

  void update(float dt) override {
    for (auto n : nodes)
      n->update(dt);
  }

  void draw() override {
    drawText(150, 320, "FRONT");
    drawText(200 + nodes.size() * 60, 320, "REAR");
    for (auto n : nodes)
      n->draw(50, 50, false);
  }
};

// --------------------------- QUEUE (CIRCULAR) ---------------------------
class DS_CircularQueue : public DataStructure {
  Node *arr[8];
  int front = -1, rear = -1;
  int size = 8;

public:
  DS_CircularQueue() {
    for (int i = 0; i < size; ++i)
      arr[i] = nullptr;
  }
  string getName() override { return "Circular Queue (Size 8)"; }

  void insert(int val) override {
    if ((front == 0 && rear == size - 1) || (rear == (front - 1) % (size - 1)))
      return;
    playSound(0);
    if (front == -1) {
      front = rear = 0;
    } else if (rear == size - 1 && front != 0) {
      rear = 0;
    } else {
      rear++;
    }

    Vec2 pos = getPos(rear);
    arr[rear] = new Node(val, Vec2(640, 360));
    arr[rear]->targetPos = pos;
  }

  void remove() override {
    if (front == -1)
      return;
    playSound(2);
    delete arr[front];
    arr[front] = nullptr;

    if (front == rear) {
      front = rear = -1;
    } else if (front == size - 1) {
      front = 0;
    } else {
      front++;
    }
  }

  Vec2 getPos(int idx) {
    float angle = idx * (2 * 3.14159f / size);
    return Vec2(640 + 200 * cos(angle) - 25, 360 + 200 * sin(angle) - 25);
  }

  void search(int val) override {
    playSound(3);
    for (int i = 0; i < size; ++i) {
      if (arr[i]) {
        if (arr[i]->value == val)
          arr[i]->highlight(0, 1, 0);
        else
          arr[i]->highlight(1, 0, 0);
      }
    }
  }

  void update(float dt) override {
    for (int i = 0; i < size; ++i)
      if (arr[i])
        arr[i]->update(dt);
  }

  void draw() override {
    for (int i = 0; i < size; ++i) {
      Vec2 p = getPos(i);
      drawRect(p.x, p.y, 50, 50, 0.3f, 0.3f, 0.3f, false);
      drawText(p.x + 20, p.y - 20, to_string(i));
    }
    for (int i = 0; i < size; ++i)
      if (arr[i])
        arr[i]->draw(50, 50, false);

    if (front != -1) {
      Vec2 p = getPos(front);
      drawText(p.x, p.y + 60, "F", GLUT_BITMAP_TIMES_ROMAN_24, 1, 1, 0);
    }
    if (rear != -1) {
      Vec2 p = getPos(rear);
      drawText(p.x + 40, p.y + 60, "R", GLUT_BITMAP_TIMES_ROMAN_24, 0, 1, 1);
    }
  }
};

// --------------------------- LINKED LIST (SINGLY) ---------------------------
class DS_LinkedList : public DataStructure {
  Node *head = nullptr;

public:
  string getName() override { return "Singly Linked List"; }
  bool supportsRandomAccess() override { return true; }

  void insert(int val) override { insertAt(9999, val); }

  void insertAt(int idx, int val) override {
    playSound(0);
    Node *n = new Node(val, Vec2(100, 600));

    if (idx == 0 || !head) {
      n->next = head;
      head = n;
    } else {
      Node *temp = head;
      int curr = 0;
      while (temp->next && curr < idx - 1) {
        temp = temp->next;
        curr++;
      }
      n->next = temp->next;
      temp->next = n;
    }
    recalcPositions();
  }

  void remove() override { removeAt(9999); }

  void removeAt(int idx) override {
    if (!head)
      return;
    playSound(2);

    if (idx == 0) {
      Node *toDel = head;
      head = head->next;
      delete toDel;
    } else {
      Node *temp = head;
      int curr = 0;
      while (temp->next && curr < idx - 1) {
        temp = temp->next;
        curr++;
      }
      if (temp->next) {
        Node *toDel = temp->next;
        temp->next = toDel->next;
        delete toDel;
      }
    }
    recalcPositions();
  }

  void recalcPositions() {
    Node *temp = head;
    int i = 0;
    while (temp) {
      temp->targetPos = Vec2(100 + i * 140, 300);
      temp = temp->next;
      i++;
    }
  }

  void search(int val) override {
    playSound(3);
    Node *temp = head;
    while (temp) {
      if (temp->value == val)
        temp->highlight(0, 1, 0);
      else
        temp->highlight(1, 0, 0);
      temp = temp->next;
    }
  }

  void update(float dt) override {
    Node *temp = head;
    while (temp) {
      temp->update(dt);
      temp = temp->next;
    }
  }

  void draw() override {
    Node *temp = head;
    while (temp) {
      temp->draw(50, 50, true);
      if (temp->next) {
        Vec2 start(temp->pos.x + 50, temp->pos.y + 25);
        Vec2 end(temp->next->pos.x, temp->next->pos.y + 25);
        drawArrow(start, end);
      }
      if (temp->next)
        drawText(temp->pos.x + 60, temp->pos.y + 30,
                 "Next:" + toHex(temp->next->id), GLUT_BITMAP_HELVETICA_10, 0.6,
                 0.6, 0.6);
      else
        drawText(temp->pos.x + 60, temp->pos.y + 30, "Next: NULL",
                 GLUT_BITMAP_HELVETICA_10, 0.6, 0.6, 0.6);

      temp = temp->next;
    }
    if (head)
      drawText(head->pos.x, head->pos.y + 70, "HEAD");
  }
};

// --------------------------- LINKED LIST (DOUBLY) ---------------------------
class DS_DoublyLinkedList : public DataStructure {
  Node *head = nullptr;

public:
  string getName() override { return "Doubly Linked List"; }
  bool supportsRandomAccess() override { return true; }

  void insert(int val) override { insertAt(9999, val); }

  void insertAt(int idx, int val) override {
    playSound(0);
    Node *n = new Node(val, Vec2(100, 600));

    if (idx == 0 || !head) {
      n->next = head;
      if (head)
        head->prev = n;
      head = n;
    } else {
      Node *temp = head;
      int curr = 0;
      while (temp->next && curr < idx - 1) {
        temp = temp->next;
        curr++;
      }
      n->next = temp->next;
      if (temp->next)
        temp->next->prev = n;
      temp->next = n;
      n->prev = temp;
    }
    recalcPositions();
  }

  void remove() override { removeAt(9999); }

  void removeAt(int idx) override {
    if (!head)
      return;
    playSound(2);

    if (idx == 0) {
      Node *toDel = head;
      head = head->next;
      if (head)
        head->prev = nullptr;
      delete toDel;
    } else {
      Node *temp = head;
      int curr = 0;
      while (temp->next && curr < idx - 1) {
        temp = temp->next;
        curr++;
      }
      if (temp->next) {
        Node *toDel = temp->next;
        temp->next = toDel->next;
        if (toDel->next)
          toDel->next->prev = temp;
        delete toDel;
      }
    }
    recalcPositions();
  }

  void recalcPositions() {
    Node *temp = head;
    int i = 0;
    while (temp) {
      temp->targetPos = Vec2(100 + i * 160, 300);
      temp = temp->next;
      i++;
    }
  }

  void search(int val) override {
    playSound(3);
    Node *temp = head;
    while (temp) {
      if (temp->value == val)
        temp->highlight(0, 1, 0);
      else
        temp->highlight(1, 0, 0);
      temp = temp->next;
    }
  }

  void update(float dt) override {
    Node *temp = head;
    while (temp) {
      temp->update(dt);
      temp = temp->next;
    }
  }

  void draw() override {
    Node *temp = head;
    while (temp) {
      temp->draw(50, 50, true);
      if (temp->next) {
        Vec2 s1(temp->pos.x + 50, temp->pos.y + 35);
        Vec2 e1(temp->next->pos.x, temp->next->pos.y + 35);
        drawArrow(s1, e1, 0.8, 0.8, 1.0);

        Vec2 s2(temp->next->pos.x, temp->next->pos.y + 15);
        Vec2 e2(temp->pos.x + 50, temp->pos.y + 15);
        drawArrow(s2, e2, 1.0, 0.8, 0.8);
      }
      temp = temp->next;
    }
  }
};

// --------------------------- LINKED LIST (CIRCULAR)
// ---------------------------
class DS_CircularLinkedList : public DataStructure {
  Node *head = nullptr;

public:
  string getName() override { return "Circular Linked List"; }
  bool supportsRandomAccess() override { return true; }

  void insert(int val) override { insertAt(9999, val); }

  void insertAt(int idx, int val) override {
    playSound(0);
    Node *n = new Node(val, Vec2(100, 600));

    if (!head) {
      head = n;
      n->next = head; // Point to self
    } else if (idx == 0) {
      Node *tail = head;
      while (tail->next != head)
        tail = tail->next;
      n->next = head;
      tail->next = n;
      head = n;
    } else {
      Node *temp = head;
      int curr = 0;
      while (temp->next != head && curr < idx - 1) {
        temp = temp->next;
        curr++;
      }
      n->next = temp->next;
      temp->next = n;
    }
    recalcPositions();
  }

  void remove() override { removeAt(9999); }

  void removeAt(int idx) override {
    if (!head)
      return;
    playSound(2);

    if (head->next == head) { // Only one node
      delete head;
      head = nullptr;
    } else if (idx == 0) {
      Node *tail = head;
      while (tail->next != head)
        tail = tail->next;
      Node *toDel = head;
      head = head->next;
      tail->next = head;
      delete toDel;
    } else {
      Node *temp = head;
      int curr = 0;
      while (temp->next != head && curr < idx - 1) {
        temp = temp->next;
        curr++;
      }
      if (temp->next != head) {
        Node *toDel = temp->next;
        temp->next = toDel->next;
        delete toDel;
      }
    }
    recalcPositions();
  }

  void recalcPositions() {
    if (!head)
      return;
    Node *temp = head;
    int i = 0;
    do {
      temp->targetPos = Vec2(100 + i * 140, 300);
      temp = temp->next;
      i++;
    } while (temp != head);
  }

  void search(int val) override {
    playSound(3);
    if (!head)
      return;
    Node *temp = head;
    do {
      if (temp->value == val)
        temp->highlight(0, 1, 0);
      else
        temp->highlight(1, 0, 0);
      temp = temp->next;
    } while (temp != head);
  }

  void update(float dt) override {
    if (!head)
      return;
    Node *temp = head;
    do {
      temp->update(dt);
      temp = temp->next;
    } while (temp != head);
  }

  void draw() override {
    if (!head)
      return;
    Node *temp = head;
    do {
      temp->draw(50, 50, true);
      if (temp->next != head) {
        Vec2 start(temp->pos.x + 50, temp->pos.y + 25);
        Vec2 end(temp->next->pos.x, temp->next->pos.y + 25);
        drawArrow(start, end);
      } else {
        // Draw curve back to head
        Vec2 start(temp->pos.x + 25, temp->pos.y);
        Vec2 end(head->pos.x + 25, head->pos.y);
        drawCurvedArrow(start, end);
      }

      if (temp->next)
        drawText(temp->pos.x + 60, temp->pos.y + 30,
                 "Next:" + toHex(temp->next->id), GLUT_BITMAP_HELVETICA_10, 0.6,
                 0.6, 0.6);

      temp = temp->next;
    } while (temp != head);
    if (head)
      drawText(head->pos.x, head->pos.y + 70, "HEAD");
  }
};

// --------------------------- PRIORITY QUEUE ---------------------------
class DS_PriorityQueue : public DataStructure {
  vector<Node *> nodes;

public:
  string getName() override { return "Priority Queue"; }

  void insert(int val) override {
    playSound(0);
    int p = rand() % 10 + 1;
    Vec2 startPos(100, 600);
    Node *n = new Node(val, startPos);
    n->priority = p;

    auto it = nodes.begin();
    while (it != nodes.end() && (*it)->priority >= p) {
      it++;
    }
    nodes.insert(it, n);
    recalcPositions();
  }

  void remove() override {
    if (nodes.empty())
      return;
    playSound(2);
    delete nodes.front();
    nodes.erase(nodes.begin());
    recalcPositions();
  }

  void recalcPositions() {
    for (int i = 0; i < nodes.size(); ++i) {
      nodes[i]->targetPos = Vec2(100 + i * 70, 300);
    }
  }

  void search(int val) override {
    playSound(3);
    for (auto n : nodes) {
      if (n->value == val)
        n->highlight(0, 1, 0);
      else
        n->highlight(1, 0, 0);
    }
  }

  void update(float dt) override {
    for (auto n : nodes)
      n->update(dt);
  }

  void draw() override {
    for (auto n : nodes)
      n->draw(50, 50, false);
  }
};

// --------------------------- DEQUE ---------------------------
class DS_Deque : public DataStructure {
  deque<Node *> nodes;

public:
  string getName() override { return "Deque"; }
  bool supportsRandomAccess() override { return true; }

  void insert(int val) override { insertAt(9999, val); }
  void insertAt(int idx, int val) override {
    playSound(0);
    Node *n = new Node(val, Vec2(640, 600));
    if (idx == 0)
      nodes.push_front(n);
    else
      nodes.push_back(n);
    recalcPositions();
  }

  void remove() override { removeAt(9999); }
  void removeAt(int idx) override {
    if (nodes.empty())
      return;
    playSound(2);
    if (idx == 0) {
      delete nodes.front();
      nodes.pop_front();
    } else {
      delete nodes.back();
      nodes.pop_back();
    }
    recalcPositions();
  }

  void recalcPositions() {
    float startX = 640 - (nodes.size() * 60) / 2;
    for (int i = 0; i < nodes.size(); ++i) {
      nodes[i]->targetPos = Vec2(startX + i * 60, 300);
    }
  }

  void search(int val) override {
    playSound(3);
    for (auto n : nodes) {
      if (n->value == val)
        n->highlight(0, 1, 0);
      else
        n->highlight(1, 0, 0);
    }
  }

  void update(float dt) override {
    for (auto n : nodes)
      n->update(dt);
  }

  void draw() override {
    drawText(600, 250, "Front <-> Back");
    for (auto n : nodes)
      n->draw(50, 50, false);
  }
};

// ==================================================================================
//                                  MAIN APPLICATION
// ==================================================================================
DataStructure *currentDS = nullptr;
int selectedDSIndex = 0;
bool waitingForIndex = false;
int inputIndex = 0;
string inputBuffer = "";
bool isInsertMode = true;

void initDS(int idx) {
  if (currentDS)
    delete currentDS;
  switch (idx) {
  case 0:
    currentDS = new DS_Array();
    break;
  case 1:
    currentDS = new DS_Stack();
    break;
  case 2:
    currentDS = new DS_Queue();
    break;
  case 3:
    currentDS = new DS_CircularQueue();
    break;
  case 4:
    currentDS = new DS_LinkedList();
    break;
  case 5:
    currentDS = new DS_DoublyLinkedList();
    break;
  case 6:
    currentDS = new DS_PriorityQueue();
    break;
  case 7:
    currentDS = new DS_Deque();
    break;
  case 8:
    currentDS = new DS_CircularLinkedList();
    break;
  default:
    currentDS = new DS_Array();
    break;
  }
  selectedDSIndex = idx;
  waitingForIndex = false;
  inputBuffer = "";
}

void display() {
  glClear(GL_COLOR_BUFFER_BIT);
  glLoadIdentity();

  drawRect(0, 0, 1280, 720, 0.1f, 0.1f, 0.15f, true);

  drawText(10, 690, "DATA STRUCTURE VISUALIZATION", GLUT_BITMAP_TIMES_ROMAN_24,
           1, 1, 0);

  string menu = "1:Array 2:Stack 3:Queue 4:CircQueue 5:LinkedList 6:DbLinkList "
                "7:PrioQueue 8:Deque 9:CircLinkList";
  drawText(10, 660, menu, GLUT_BITMAP_HELVETICA_12, 0.8, 0.8, 0.8);

  string controls = "Controls: [I]nsert Tail  [A]Insert Head  [D]Delete Tail  "
                    "[E]Delete Head  [S]earch  [R]eset";
  if (currentDS && currentDS->supportsRandomAccess()) {
    controls += "  [P]Insert At...  [X]Delete At...";
  }
  if (currentDS && currentDS->supportsSorting()) {
    controls += "  SORT: [B]ubble [L]Selection [N]Insertion [M]Merge [Q]Quick";
  }
  drawText(10, 640, controls, GLUT_BITMAP_HELVETICA_12, 0.8, 0.8, 0.8);

  if (currentDS) {
    drawText(500, 600, currentDS->getName(), GLUT_BITMAP_TIMES_ROMAN_24, 0, 1,
             1);
    currentDS->draw();
  }

  if (waitingForIndex) {
    drawRect(400, 350, 480, 100, 0.2, 0.2, 0.2, true);
    drawRect(400, 350, 480, 100, 1, 1, 1, false);
    string prompt = isInsertMode ? "Enter Index to Insert At: "
                                 : "Enter Index to Delete At: ";
    drawText(420, 400, prompt + inputBuffer, GLUT_BITMAP_TIMES_ROMAN_24, 1, 1,
             0);
  }

  glutSwapBuffers();
}

void timer(int val) {
  if (currentDS)
    currentDS->update(0.016f);
  glutPostRedisplay();
  glutTimerFunc(16, timer, 0);
}

void keyboard(unsigned char key, int x, int y) {
  if (key == 27)
    exit(0);

  if (waitingForIndex) {
    if (key >= '0' && key <= '9') {
      inputBuffer += key;
    } else if (key == 8) { // Backspace
      if (inputBuffer.length() > 0)
        inputBuffer.pop_back();
    } else if (key == 13) { // Enter
      int idx = inputBuffer.empty() ? 0 : stoi(inputBuffer);
      if (isInsertMode)
        currentDS->insertAt(idx, rand() % 99 + 1);
      else
        currentDS->removeAt(idx);
      waitingForIndex = false;
      inputBuffer = "";
    }
    return;
  }

  if (key >= '1' && key <= '9') {
    initDS(key - '1');
    return;
  }

  if (!currentDS)
    return;

  int val = rand() % 99 + 1;

  switch (tolower(key)) {
  case 'i':
    currentDS->insert(val);
    break; // Tail
  case 'a':
    currentDS->insertAt(0, val);
    break;  // Head
  case 'p': // Insert At
    if (currentDS->supportsRandomAccess()) {
      waitingForIndex = true;
      isInsertMode = true;
      inputBuffer = "";
    }
    break;

  case 'd':
    currentDS->remove();
    break; // Tail
  case 'e':
    currentDS->removeAt(0);
    break;  // Head
  case 'x': // Delete At
    if (currentDS->supportsRandomAccess()) {
      waitingForIndex = true;
      isInsertMode = false;
      inputBuffer = "";
    }
    break;

  case 's':
    currentDS->search(val);
    break;
  case 'r':
    initDS(selectedDSIndex);
    break;

  // Sorting
  case 'b':
    if (currentDS->supportsSorting())
      currentDS->startSort(0);
    break; // Bubble
  case 'l':
    if (currentDS->supportsSorting())
      currentDS->startSort(1);
    break; // Selection
  case 'n':
    if (currentDS->supportsSorting())
      currentDS->startSort(2);
    break; // Insertion
  case 'm':
    if (currentDS->supportsSorting())
      currentDS->startSort(3);
    break; // Merge
  case 'q':
    if (currentDS->supportsSorting())
      currentDS->startSort(4);
    break; // Quick
  }
}

void reshape(int w, int h) {
  glViewport(0, 0, w, h);
  glMatrixMode(GL_PROJECTION);
  glLoadIdentity();
  gluOrtho2D(0, 1280, 0, 720);
  glMatrixMode(GL_MODELVIEW);
}

int main(int argc, char **argv) {
  srand(time(0));
  glutInit(&argc, argv);
  glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
  glutInitWindowSize(1280, 720);
  glutCreateWindow("Data Structure Visualization");

  glewInit();

  initDS(0);

  glutDisplayFunc(display);
  glutReshapeFunc(reshape);
  glutKeyboardFunc(keyboard);
  glutTimerFunc(16, timer, 0);

  glutMainLoop();
  return 0;
}
