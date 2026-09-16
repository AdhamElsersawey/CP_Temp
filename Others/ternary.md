# Ternary Search — Competitive Programming Reference

## 1. When Can I Use Ternary Search?

Ternary Search works on a **unimodal function** over a given interval.

### Minimum

The function decreases, reaches a minimum, then increases:

```text
decreasing → minimum → increasing

\        /
 \      /
  \____/
```

### Maximum

The function increases, reaches a maximum, then decreases:

```text
increasing → maximum → decreasing

  /\
 /  \
/    \
```

### Key Question

> **Does the function change direction only once?**

If yes, Ternary Search may be applicable.

---

## 2. How to Prove a Function Is Unimodal?

### Method 1: Derivative

For a minimum at `x₀`:

$$
f'(x) < 0 \quad \text{before } x_0
$$

$$
f'(x) > 0 \quad \text{after } x_0
$$

Therefore:

```text
decreasing → x₀ → increasing
```

For a maximum:

```text
increasing → x₀ → decreasing
```

---

## 3. Convex / Concave Functions

A useful shortcut is the second derivative.

### Convex

If:

$$
f''(x) \ge 0
$$

the function is **convex**, so it has a global minimum.

```text
\      /
 \    /
  \__/
```

### Concave

If:

$$
f''(x) \le 0
$$

the function is **concave**, so it has a global maximum.

```text
  /\
 /  \
/    \
```

> Note: Convexity guarantees a global minimum, but not necessarily a **unique** minimum. A function can have multiple points with the same minimum value.

---

## 4. Common Case: Quadratic Functions

For:

$$
f(x) = ax^2 + bx + c
$$

### If `a > 0`

The parabola opens upward:

```text
\      /
 \    /
  \__/
```

→ One minimum.

### If `a < 0`

The parabola opens downward:

```text
  /\
 /  \
/    \
```

→ One maximum.

Therefore, quadratic functions are a common case where Ternary Search can be used.

---

## 5. Geometry: Minimize Squared Distance

When minimizing a distance, usually work with **squared distance**:

$$
d^2 = (x_1-x_2)^2 + (y_1-y_2)^2
$$

Instead of:

$$
d = \sqrt{(x_1-x_2)^2 + (y_1-y_2)^2}
$$

We can remove the square root because `sqrt(x)` is strictly increasing:

$$
\arg\min d = \arg\min d^2
$$

This is often simpler and avoids unnecessary floating-point operations.

---

## 6. Constant-Velocity Movement

A very common geometry pattern:

A point moves with constant velocity:

$$
P(t) = P_0 + tV
$$

The squared distance from another moving point can be written as:

$$
D^2(t) = |P_0 + tV|^2
$$

Expanding:

$$
D^2(t) = at^2 + bt + c
$$

This is a quadratic function.

If:

$$
a > 0
$$

it is convex and therefore has one minimum.

### Typical Problem Pattern

> Two objects move linearly between two positions. Find their minimum distance during the movement.

Think:

```text
Position
   ↓
Relative Position
   ↓
Squared Distance
   ↓
Quadratic Function
   ↓
Convex
   ↓
One Minimum
   ↓
Ternary Search
```

---

## 7. When NOT to Use Ternary Search

Do **not** use Ternary Search just because a function is continuous or looks curved.

For example:

```text
\___/ \___/
```

has multiple local minima.

It is not unimodal, so standard Ternary Search is not guaranteed to find the global minimum.

---

## 8. Ternary Search Checklist

When I encounter a problem that might require Ternary Search:

```text
1. Define f(x)
       ↓
2. Identify the search interval
       ↓
3. Is the function unimodal?
       ↓
4. Can I prove it?
       ↓
   - Derivative?
   - Second derivative?
   - Convex / concave?
   - Quadratic?
   - Geometry property?
       ↓
5. Am I looking for a minimum or maximum?
       ↓
6. Apply Ternary Search
```

---

## Golden Rule

> **Don't ask: "Can I use Ternary Search?"**
>
> **Ask: "Why does this function have only one optimum?"**

If you can mathematically justify the unimodal/convex/concave structure, then Ternary Search is usually a valid approach.
