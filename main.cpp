#include <benchmark/benchmark.h>
#include <cstdlib>

class Base {
public:
  virtual void DoSomeStuff() = 0;

  int Data = 0;
};

class Child1 : public Base {
public:
  virtual void DoSomeStuff() override { Data += 1; };
};

class Child2 : public Base {
public:
  virtual void DoSomeStuff() override { Data += 2; };
};

class Child3 : public Base {
public:
  virtual void DoSomeStuff() override { Data += 3; };
};

class Child4 : public Base {
public:
  virtual void DoSomeStuff() override { Data += 4; };
};

static void BM_virtual_calls(benchmark::State &state) {
  std::vector<Base *> Objects;
  Objects.reserve(state.range(0));

  for (auto _ : state) {
    state.PauseTiming();
    Objects.clear();
    std::srand(0);
    for (int i = 0; i < state.range(0); ++i) {
      int Choice = std::rand() % 4;
      Base *Obj = nullptr;
      switch (Choice) {
      case 0:
        Obj = new Child1();
        break;
      case 1:
        Obj = new Child2();
        break;
      case 2:
        Obj = new Child3();
        break;
      case 3:
        Obj = new Child4();
        break;
      }
      Objects.push_back(Obj);
    }
    state.ResumeTiming();

    for (int j = 0; j < state.range(0); ++j) {
      Objects[j]->DoSomeStuff();
    }
    benchmark::DoNotOptimize(Objects);
    benchmark::ClobberMemory();
  }
}

BENCHMARK(BM_virtual_calls)->DenseRange(0, 1000000, 200000);

struct CStyleBase {
  void (*DoSomeStuff)(CStyleBase *This);
  int Data = 0;
};

static void CDoSomeStuff1(CStyleBase *This) { This->Data += 1; }

static void CDoSomeStuff2(CStyleBase *This) { This->Data += 2; }

static void CDoSomeStuff3(CStyleBase *This) { This->Data += 3; }

static void CDoSomeStuff4(CStyleBase *This) { This->Data += 4; }

static void BM_cstyle_oop(benchmark::State &state) {
  std::vector<CStyleBase *> Objects;
  Objects.reserve(state.range(0));

  for (auto _ : state) {
    state.PauseTiming();
    Objects.clear();
    std::srand(0);
    for (int i = 0; i < state.range(0); ++i) {
      int Choice = std::rand() % 4;
      CStyleBase *Obj = new CStyleBase();
      switch (Choice) {
      case 0:
        Obj->DoSomeStuff = CDoSomeStuff1;
        break;
      case 1:
        Obj->DoSomeStuff = CDoSomeStuff2;
        break;
      case 2:
        Obj->DoSomeStuff = CDoSomeStuff3;
        break;
      case 3:
        Obj->DoSomeStuff = CDoSomeStuff4;
        break;
      }
      Objects.push_back(Obj);
    }
    state.ResumeTiming();

    for (int j = 0; j < state.range(0); ++j) {
      Objects[j]->DoSomeStuff(Objects[j]);
    }
    benchmark::DoNotOptimize(Objects);
    benchmark::ClobberMemory();
  }
}

BENCHMARK(BM_cstyle_oop)->DenseRange(0, 1000000, 200000);

static void BM_cstyle_oop_no_pointer(benchmark::State &state) {
  std::vector<CStyleBase> Objects;
  Objects.reserve(state.range(0));

  for (auto _ : state) {
    state.PauseTiming();
    Objects.clear();
    std::srand(0);
    for (int i = 0; i < state.range(0); ++i) {
      int Choice = std::rand() % 4;
      CStyleBase Obj = CStyleBase();
      switch (Choice) {
      case 0:
        Obj.DoSomeStuff = CDoSomeStuff1;
        break;
      case 1:
        Obj.DoSomeStuff = CDoSomeStuff2;
        break;
      case 2:
        Obj.DoSomeStuff = CDoSomeStuff3;
        break;
      case 3:
        Obj.DoSomeStuff = CDoSomeStuff4;
        break;
      }
      Objects.push_back(Obj);
    }
    state.ResumeTiming();

    for (int j = 0; j < state.range(0); ++j) {
      Objects[j].DoSomeStuff(&Objects[j]);
    }
    benchmark::DoNotOptimize(Objects);
    benchmark::ClobberMemory();
  }
}

BENCHMARK(BM_cstyle_oop_no_pointer)->DenseRange(0, 1000000, 200000);

BENCHMARK_MAIN();
