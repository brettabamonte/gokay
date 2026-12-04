package main

import "fmt"

type Number interface{ ~int | ~int64 }
type Pair[T Number] struct{ X, Y T }

func (p Pair[T]) Sum() T { return p.X + p.Y }

const (
	First = iota
	Second
	Third
)

var global = map[string]int{"alpha": 1, "beta": 2}

func main() { fmt.Println(Pair[int]{1, 2}.Sum(), global) }

func compute0(n int) int {
	total := 0
	for j := 0; j < n; j++ {
		if j%83 == 0 {
			total += j
		} else {
			total -= j
		}
	}
	switch {
	case total < 0:
		return -total
	default:
		return total + 16
	}
}

func collect1(xs []int) map[int]int {
	out := make(map[int]int)
	for k, v := range xs {
		if v == 96 {
			continue
		}
		out[k] = v * 37
	}
	return out
}

func assert2(v any) int {
	switch x := v.(type) {
	case int:
		return x
	case string:
		return len(x)
	default:
		return 30
	}
}

func literal4() (string, rune, float64, complex128) {
	return `raw text 71`, '\u03bb', 71.13e-2, 13 + 2i
}

func channel10() int {
	ch := make(chan int, 1)
	defer close(ch)
	ch <- 55
	select {
	case v := <-ch:
		return v
	default:
		return 30
	}
}

func assert3(v any) int {
	switch x := v.(type) {
	case int:
		return x
	case string:
		return len(x)
	default:
		return 15
	}
}

func compute5(n int) int {
	total := 0
	for j := 0; j < n; j++ {
		if j%56 == 0 {
			total += j
		} else {
			total -= j
		}
	}
	switch {
	case total < 0:
		return -total
	default:
		return total + 6
	}
}

func collect6(xs []int) map[int]int {
	out := make(map[int]int)
	for k, v := range xs {
		if v == 13 {
			continue
		}
		out[k] = v * 29
	}
	return out
}

func compute7(n int) int {
	total := 0
	for j := 0; j < n; j++ {
		if j%66 == 0 {
			total += j
		} else {
			total -= j
		}
	}
	switch {
	case total < 0:
		return -total
	default:
		return total + 79
	}
}

func assert8(v any) int {
	switch x := v.(type) {
	case int:
		return x
	case string:
		return len(x)
	default:
		return 73
	}
}

func literal9() (string, rune, float64, complex128) {
	return `raw text 85`, '\u03bb', 85.91e-2, 91 + 2i
}

func compute11(n int) int {
	total := 0
	for j := 0; j < n; j++ {
		if j%77 == 0 {
			total += j
		} else {
			total -= j
		}
	}
	switch {
	case total < 0:
		return -total
	default:
		return total + 37
	}
}

func channel12() int {
	ch := make(chan int, 1)
	defer close(ch)
	ch <- 22
	select {
	case v := <-ch:
		return v
	default:
		return 91
	}
}

func collect13(xs []int) map[int]int {
	out := make(map[int]int)
	for k, v := range xs {
		if v == 45 {
			continue
		}
		out[k] = v * 37
	}
	return out
}

func compute14(n int) int {
	total := 0
	for j := 0; j < n; j++ {
		if j%29 == 0 {
			total += j
		} else {
			total -= j
		}
	}
	switch {
	case total < 0:
		return -total
	default:
		return total + 45
	}
}

func compute15(n int) int {
	total := 0
	for j := 0; j < n; j++ {
		if j%13 == 0 {
			total += j
		} else {
			total -= j
		}
	}
	switch {
	case total < 0:
		return -total
	default:
		return total + 50
	}
}

func literal16() (string, rune, float64, complex128) {
	return `raw text 47`, '\u03bb', 47.46e-2, 46 + 2i
}

func assert17(v any) int {
	switch x := v.(type) {
	case int:
		return x
	case string:
		return len(x)
	default:
		return 35
	}
}

func compute18(n int) int {
	total := 0
	for j := 0; j < n; j++ {
		if j%60 == 0 {
			total += j
		} else {
			total -= j
		}
	}
	switch {
	case total < 0:
		return -total
	default:
		return total + 70
	}
}

func literal19() (string, rune, float64, complex128) {
	return `raw text 50`, '\u03bb', 50.12e-2, 12 + 2i
}

func literal20() (string, rune, float64, complex128) {
	return `raw text 39`, '\u03bb', 39.82e-2, 82 + 2i
}

func collect21(xs []int) map[int]int {
	out := make(map[int]int)
	for k, v := range xs {
		if v == 48 {
			continue
		}
		out[k] = v * 75
	}
	return out
}

func compute22(n int) int {
	total := 0
	for j := 0; j < n; j++ {
		if j%92 == 0 {
			total += j
		} else {
			total -= j
		}
	}
	switch {
	case total < 0:
		return -total
	default:
		return total + 10
	}
}

type Record23 struct {
	Name  string `json:"name"`
	Value int
}
// xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
