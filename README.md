# TurtleBot Ball Collector — route decision module

A C program I wrote for a university TurtleBot competition. My part of the project was the
**decision layer**: given the positions of the balls on the field, decide which order the robot
visits them in and exactly which path it drives, so that it clears every ball in the shortest
distance without hitting anything on the way.

## The competition

Two robots on one field. Each team's balls start on its own half, and each robot has to carry the
opposing team's balls over to their side. The robot that clears its half first wins.

A round starts with three balls on our side and three on theirs. Their robot can throw one or two
of its own balls over to us, so our side holds anywhere between three and five balls at a time. Six
would mean they had cleared their whole half, which means we have already lost - so five is the
real ceiling, not an arbitrary number.

I did not do the detection. A teammate's node found the balls and published their coordinates. My
module took those coordinates and answered one question: **what order, and what path.**
A third teammate drove the robot along it.

## It ran

This was not a paper exercise. It ran on the robot in the competition, and after the run we checked
the balls on the field: the order it had chosen was the shortest one.

## When I wrote it

I wrote this in my first year, before I had studied algorithms, optimization or computational geometry. I did not know those names then. Everything in it came from school geometry and calculus. I worked out the distances and the offsets by hand and turned them into code.

## What it does

Input: the robot's current position, and up to five ball positions.

1. Enumerate the visiting orders (brute force, 5! = 120 at most).
2. For each order, build the *offset* path — the line the robot actually drives, shifted clear of
   the wall and of the balls rather than running straight through them.
3. Score it: the run from the robot's current position to the first ball, each leg of the tour, and
   the final run to the delivery line.
4. Reject any order whose legs would clip a ball that has not been collected yet.
5. Print the best order, its total distance, the offset waypoints, and the full path including the
   intermediate points on the delivery line.

### The geometry

Two constants drive everything:

| constant | value | meaning |
| --- | --- | --- |
| `r` | 0.2 | how far the driven path is offset from the wall / the waypoint line |
| `w` | 0.306 | robot width, so `w / 2 = 0.153` is the safety band around each leg |

`frp()` builds the offset path. Each waypoint is pushed by `r` along the normal of the segment it
belongs to, then the whole polyline is iterated 100 times so the offsets settle into a consistent
shape instead of each point being shifted against a different line.

The feasibility test walks each leg and checks every ball not yet collected: if a ball falls inside
a band of `w / 2` on either side of the leg, and lies beyond the leg's start, that order is thrown
out. This is what stops the "shortest" tour from being one that drives through a ball it still has
to pick up.

## Build and run

```sh
gcc -std=c99 -O2 -o best_route best_route.c -lm
echo 5 | ./best_route
```

The single input is the number of balls (1–5). The ball coordinates are set in `main()`; in the
real run they came from the detection node, and the values in the source are the test positions.

Example output for 5 balls:

```
5	3	2	4	1
9.476497
-1.282493,0.297328	-1.579553,1.098927	-0.577181,-0.090980	-0.183333,-0.540028	-1.062755,-0.919719

-1.282493,0.297328	-0.200000,0.656527	-1.579553,1.098927	-0.200000,0.227461	...
```

Best order is `5 3 2 4 1` for a total of `9.476497`, then the offset waypoints, then the full path.

## Limitations

These are real, and I would fix them now:

- **Brute force, and the loops are hand-unrolled.** Five is the game's ceiling, so 5! = 120 orders is
  all the search ever has to cover, and brute force is the right call here. What is wrong is the
  implementation: three copies of the same nested loop, one for n = 3, one for n = 4, one for n = 5.
  A permutation generator plus one scoring loop would be shorter and would not need rewriting the
  day the rules change.
- **Straight-line feasibility only.** The check is a band test against a segment. It does not model
  the robot's turning radius or its arc paths, so a tour that passes the check can still be tight
  in practice.
- **No real input.** Only the ball count is read; the coordinates are hardcoded, which makes the
  module awkward to test on its own.
- **It prints instead of returning.** The path goes to stdout rather than back to the controller as
  a struct.
- Two unused variables and an unchecked `scanf` are still in the source.

## What I'd change

- Generate permutations properly, then use Held–Karp so the search scales past five balls.
- Read the ball positions from stdin or a file so the planner can be tested without the robot.
- Return the path as a structure for the controller, and keep printing behind a `--verbose` flag.
- Model the robot as a circle with a turning radius and check the actual arcs, not the chords.

## Notes on the code

Written in Turbo C++ on Windows and changed as little as possible so it compiles today: a
`swapf()` for floats was added because the original XOR swap took `int *` and was being handed
`float *` (it happened to work, but it was undefined behaviour and the compiler said so), and the
build is now `-std=c99`. The algorithm is untouched.
