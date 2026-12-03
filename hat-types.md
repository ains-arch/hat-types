---
marp: true
theme: gaia
paginate: true
---

<!-- _class: lead -->

# Hat Types

## by Ainslee Archibald

### C++ Meetup · December 2026 · Lightning Talks

---

<style scoped>
section {
  display: flex;
  flex-direction: column;
  justify-content: center;
  align-items: center;
  text-align: center;
  gap: 1.6em;
}
h1 { font-size: 1.4em; margin: 0; }
pre { font-size: 18px; line-height: 1.25; text-align: center; }
.punchline { font-size: 1.15em; margin: 0; }
</style>

# I have a big bag of integers.

```
           _______
           |     |
            \___/
            [42]
            \ | /
             \|/
        .-"""""""-.
       /  7  -3  99  \
       |   0   256   |
       |   5  13   1 |
       \             /
         '-._____.-'
```

<p class="punchline">I want to take each int out and put a hat on it so I can tell them apart.</p>

---

<!-- _class: lead -->
<!-- TODO: add a wizard hat -->

<style scoped>
.big-int {
  font-size: 350px;
  line-height: 1;
  font-weight: bold;
  margin: 0;
}
</style>

<p class="big-int">5</p>

---

<!-- _class: lead -->

<style scoped>
pre {
  font-size: 0.9em;
  line-height: 1.4;
  text-align: center;
}
</style>

```c++
int five = 5;
```

---

<!-- _class: lead -->

<style scoped>
pre {
  font-size: 0.9em;
  line-height: 1.4;
  text-align: center;
}
</style>

```c++
uint8_t five = 5;
```

---

<!-- _class: lead -->

<style scoped>
pre {
  font-size: 0.9em;
  line-height: 1.4;
  text-align: center;
}
</style>

```c++
auto five = 5;
```

---

<style scoped>
section {
  display: flex;
  justify-content: center;
  align-items: center;
}
pre {
  font-size: 0.9em;
  line-height: 1.4;
  text-align: center;
}
.punchline {
  position: absolute;
  bottom: 40px;
  left: 0;
  right: 0;
  text-align: center;
  font-size: 1.15em;
  margin: 0;
}
</style>

```c++
auto five = 5;
```

<p class="punchline">Identifier Hat</p>

---

<!-- _class: lead -->

<style scoped>
pre {
  font-size: 0.9em;
  line-height: 1.4;
  text-align: left;
  padding: 0.5em;
}
</style>

```c++
int make_hat_int(int i) { return i; }
struct HatInt {
  int value;
  HatInt(int i) {
    value = make_hat_int(i);
  }
};
```

---

<!-- _class: lead -->

<style scoped>
pre {
  font-size: 0.9em;
  line-height: 1.4;
  text-align: left;
  padding: 0.5em;
}
</style>

```c++
template <int HeadSize>
struct HatInt {
  int value;
  HatInt(int i) {
    value = make_hat<HeadSize>(i);
  }
};
```

---

<!-- _class: lead -->

<style scoped>
pre {
  font-size: 0.9em;
  line-height: 1.4;
  text-align: left;
  padding: 0.5em;
}
</style>

```c++
template <int HeadSize>
int make_hat(int i) {
  if (i <= HeadSize) {
    throw std::runtime_error("not hat enough");
  }
  return i;
}
```

---

<!-- _class: lead -->

<style scoped>
pre {
  font-size: 0.9em;
  line-height: 1.4;
  text-align: left;
  padding: 0.5em;
}
</style>

```c++
template <int HeadSize>
int make_hat(int i) {
  if (i <= HeadSize) {
    std::abort();
  }
  return i;
}
```

---

<!-- _class: lead -->

<style scoped>
pre {
  font-size: 0.9em;
  line-height: 1.4;
  text-align: left;
  padding: 0.5em;
}
</style>

```c++
template <int HeadSize>
std::optional<int> make_hat(int i) {
  if (i <= HeadSize) {
    return std::nullopt;
  }
  return i;
}
```

---

<style scoped>
pre {
  font-size: 0.9em;
  line-height: 1.2;
  text-align: left;
  padding: 0.5em;
}
.punchline {
  position: absolute;
  bottom: 40px;
  left: 0;
  right: 0;
  text-align: center;
  font-size: 1.15em;
  line-height: 1.2;
  margin: 0;
}
</style>

```c++
template <int HeadSize>
std::optional<int> make_hat(int i) {
  if (i <= HeadSize) {
    return std::nullopt;
  }
  return i;
}

template <int HeadSize>
struct HatInt {
  int value;
  HatInt(int i) {
    value = make_hat<HeadSize>(i);
  }
};
```

<p class="punchline">Constructor Hat</p>

---

<!-- _class: lead -->

<style scoped>
pre {
  font-size: 0.9em;
  line-height: 1.4;
  text-align: left;
  padding: 0.5em;
}
</style>

```c++
struct HatType {
  static constexpr int value = 5;
};
```

---

<!-- _class: lead -->

<style scoped>
pre {
  font-size: 0.9em;
  line-height: 1.4;
  text-align: left;
  padding: 0.5em;
}
</style>

```c++
struct HatOne {
  int value;
};
```

---

<!-- _class: lead -->

<style scoped>
pre {
  font-size: 0.9em;
  line-height: 1.4;
  text-align: left;
  padding: 0.5em;
}
</style>

```c++
struct HatOne {
  static constexpr int value = 5;
};
struct HatTwo {
  static constexpr int value = 8;
};
struct HatInventory {
  HatOne hatOne;
  HatTwo hatTwo;
};
```

---

<!-- _class: lead -->

<style scoped>
pre {
  font-size: 0.9em;
  line-height: 1.4;
  text-align: left;
  padding: 0.5em;
}
</style>

```c++
struct CustomerHat {
  int value;
};

template <HatInventory Inventory>
struct HatStore {
  HatOne hatOne = Inventory.hatOne;
  CustomerHat customerHat;
};
```
