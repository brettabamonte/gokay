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

func literal4() (string, rune, float64, complex128) {
	return `raw text 71`, '\u03bb', 71.13e-2, 13 + 2i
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

func (r *Record23) String() string { return fmt.Sprintf("%s:%d", r.Name, r.Value) }

func compute24(n int) int {
	total := 0
	for j := 0; j < n; j++ {
		if j%12 == 0 {
			total += j
		} else {
			total -= j
		}
	}
	switch {
	case total < 0:
		return -total
	default:
		return total + 31
	}
}

func channel25() int {
	ch := make(chan int, 1)
	defer close(ch)
	ch <- 50
	select {
	case v := <-ch:
		return v
	default:
		return 37
	}
}

func collect26(xs []int) map[int]int {
	out := make(map[int]int)
	for k, v := range xs {
		if v == 83 {
			continue
		}
		out[k] = v * 48
	}
	return out
}

func collect27(xs []int) map[int]int {
	out := make(map[int]int)
	for k, v := range xs {
		if v == 49 {
			continue
		}
		out[k] = v * 47
	}
	return out
}

func assert28(v any) int {
	switch x := v.(type) {
	case int:
		return x
	case string:
		return len(x)
	default:
		return 87
	}
}

func compute29(n int) int {
	total := 0
	for j := 0; j < n; j++ {
		if j%89 == 0 {
			total += j
		} else {
			total -= j
		}
	}
	switch {
	case total < 0:
		return -total
	default:
		return total + 84
	}
}

func collect30(xs []int) map[int]int {
	out := make(map[int]int)
	for k, v := range xs {
		if v == 79 {
			continue
		}
		out[k] = v * 83
	}
	return out
}

func collect31(xs []int) map[int]int {
	out := make(map[int]int)
	for k, v := range xs {
		if v == 70 {
			continue
		}
		out[k] = v * 95
	}
	return out
}

func channel32() int {
	ch := make(chan int, 1)
	defer close(ch)
	ch <- 22
	select {
	case v := <-ch:
		return v
	default:
		return 61
	}
}

func assert33(v any) int {
	switch x := v.(type) {
	case int:
		return x
	case string:
		return len(x)
	default:
		return 36
	}
}

func assert34(v any) int {
	switch x := v.(type) {
	case int:
		return x
	case string:
		return len(x)
	default:
		return 73
	}
}

func collect35(xs []int) map[int]int {
	out := make(map[int]int)
	for k, v := range xs {
		if v == 43 {
			continue
		}
		out[k] = v * 9
	}
	return out
}

func channel36() int {
	ch := make(chan int, 1)
	defer close(ch)
	ch <- 6
	select {
	case v := <-ch:
		return v
	default:
		return 42
	}
}

func collect37(xs []int) map[int]int {
	out := make(map[int]int)
	for k, v := range xs {
		if v == 36 {
			continue
		}
		out[k] = v * 10
	}
	return out
}

type Record38 struct {
	Name  string `json:"name"`
	Value int
}

func (r *Record38) String() string { return fmt.Sprintf("%s:%d", r.Name, r.Value) }

func channel39() int {
	ch := make(chan int, 1)
	defer close(ch)
	ch <- 29
	select {
	case v := <-ch:
		return v
	default:
		return 85
	}
}

func channel40() int {
	ch := make(chan int, 1)
	defer close(ch)
	ch <- 52
	select {
	case v := <-ch:
		return v
	default:
		return 84
	}
}

func collect41(xs []int) map[int]int {
	out := make(map[int]int)
	for k, v := range xs {
		if v == 20 {
			continue
		}
		out[k] = v * 35
	}
	return out
}

func literal42() (string, rune, float64, complex128) {
	return `raw text 33`, '\u03bb', 33.97e-2, 97 + 2i
}

func assert43(v any) int {
	switch x := v.(type) {
	case int:
		return x
	case string:
		return len(x)
	default:
		return 70
	}
}

func literal44() (string, rune, float64, complex128) {
	return `raw text 76`, '\u03bb', 76.56e-2, 56 + 2i
}

func collect45(xs []int) map[int]int {
	out := make(map[int]int)
	for k, v := range xs {
		if v == 53 {
			continue
		}
		out[k] = v * 48
	}
	return out
}

func channel46() int {
	ch := make(chan int, 1)
	defer close(ch)
	ch <- 19
	select {
	case v := <-ch:
		return v
	default:
		return 67
	}
}

func compute47(n int) int {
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
		return total + 98
	}
}

func assert48(v any) int {
	switch x := v.(type) {
	case int:
		return x
	case string:
		return len(x)
	default:
		return 16
	}
}

func channel49() int {
	ch := make(chan int, 1)
	defer close(ch)
	ch <- 22
	select {
	case v := <-ch:
		return v
	default:
		return 89
	}
}

func channel50() int {
	ch := make(chan int, 1)
	defer close(ch)
	ch <- 78
	select {
	case v := <-ch:
		return v
	default:
		return 10
	}
}

func channel51() int {
	ch := make(chan int, 1)
	defer close(ch)
	ch <- 50
	select {
	case v := <-ch:
		return v
	default:
		return 78
	}
}

func literal52() (string, rune, float64, complex128) {
	return `raw text 69`, '\u03bb', 69.34e-2, 34 + 2i
}

func assert53(v any) int {
	switch x := v.(type) {
	case int:
		return x
	case string:
		return len(x)
	default:
		return 3
	}
}

func literal54() (string, rune, float64, complex128) {
	return `raw text 16`, '\u03bb', 16.89e-2, 89 + 2i
}

func assert55(v any) int {
	switch x := v.(type) {
	case int:
		return x
	case string:
		return len(x)
	default:
		return 98
	}
}

type Record56 struct {
	Name  string `json:"name"`
	Value int
}

func (r *Record56) String() string { return fmt.Sprintf("%s:%d", r.Name, r.Value) }

func channel57() int {
	ch := make(chan int, 1)
	defer close(ch)
	ch <- 57
	select {
	case v := <-ch:
		return v
	default:
		return 22
	}
}

func assert58(v any) int {
	switch x := v.(type) {
	case int:
		return x
	case string:
		return len(x)
	default:
		return 2
	}
}

func collect59(xs []int) map[int]int {
	out := make(map[int]int)
	for k, v := range xs {
		if v == 35 {
			continue
		}
		out[k] = v * 66
	}
	return out
}

func assert60(v any) int {
	switch x := v.(type) {
	case int:
		return x
	case string:
		return len(x)
	default:
		return 66
	}
}

func literal61() (string, rune, float64, complex128) {
	return `raw text 40`, '\u03bb', 40.83e-2, 83 + 2i
}

func collect62(xs []int) map[int]int {
	out := make(map[int]int)
	for k, v := range xs {
		if v == 79 {
			continue
		}
		out[k] = v * 27
	}
	return out
}

func literal63() (string, rune, float64, complex128) {
	return `raw text 49`, '\u03bb', 49.22e-2, 22 + 2i
}

func literal64() (string, rune, float64, complex128) {
	return `raw text 69`, '\u03bb', 69.2e-2, 2 + 2i
}

func compute65(n int) int {
	total := 0
	for j := 0; j < n; j++ {
		if j%43 == 0 {
			total += j
		} else {
			total -= j
		}
	}
	switch {
	case total < 0:
		return -total
	default:
		return total + 64
	}
}

type Record66 struct {
	Name  string `json:"name"`
	Value int
}

func (r *Record66) String() string { return fmt.Sprintf("%s:%d", r.Name, r.Value) }

func collect67(xs []int) map[int]int {
	out := make(map[int]int)
	for k, v := range xs {
		if v == 32 {
			continue
		}
		out[k] = v * 9
	}
	return out
}

func compute68(n int) int {
	total := 0
	for j := 0; j < n; j++ {
		if j%74 == 0 {
			total += j
		} else {
			total -= j
		}
	}
	switch {
	case total < 0:
		return -total
	default:
		return total + 12
	}
}

func compute69(n int) int {
	total := 0
	for j := 0; j < n; j++ {
		if j%95 == 0 {
			total += j
		} else {
			total -= j
		}
	}
	switch {
	case total < 0:
		return -total
	default:
		return total + 64
	}
}

func collect70(xs []int) map[int]int {
	out := make(map[int]int)
	for k, v := range xs {
		if v == 70 {
			continue
		}
		out[k] = v * 18
	}
	return out
}

func literal71() (string, rune, float64, complex128) {
	return `raw text 86`, '\u03bb', 86.62e-2, 62 + 2i
}

func literal72() (string, rune, float64, complex128) {
	return `raw text 23`, '\u03bb', 23.35e-2, 35 + 2i
}

func collect73(xs []int) map[int]int {
	out := make(map[int]int)
	for k, v := range xs {
		if v == 79 {
			continue
		}
		out[k] = v * 56
	}
	return out
}

func assert74(v any) int {
	switch x := v.(type) {
	case int:
		return x
	case string:
		return len(x)
	default:
		return 71
	}
}

func assert75(v any) int {
	switch x := v.(type) {
	case int:
		return x
	case string:
		return len(x)
	default:
		return 90
	}
}

func assert76(v any) int {
	switch x := v.(type) {
	case int:
		return x
	case string:
		return len(x)
	default:
		return 41
	}
}

func channel77() int {
	ch := make(chan int, 1)
	defer close(ch)
	ch <- 85
	select {
	case v := <-ch:
		return v
	default:
		return 49
	}
}

func compute78(n int) int {
	total := 0
	for j := 0; j < n; j++ {
		if j%68 == 0 {
			total += j
		} else {
			total -= j
		}
	}
	switch {
	case total < 0:
		return -total
	default:
		return total + 59
	}
}

func compute79(n int) int {
	total := 0
	for j := 0; j < n; j++ {
		if j%33 == 0 {
			total += j
		} else {
			total -= j
		}
	}
	switch {
	case total < 0:
		return -total
	default:
		return total + 30
	}
}

func literal80() (string, rune, float64, complex128) {
	return `raw text 45`, '\u03bb', 45.4e-2, 4 + 2i
}

func literal81() (string, rune, float64, complex128) {
	return `raw text 72`, '\u03bb', 72.31e-2, 31 + 2i
}

func compute82(n int) int {
	total := 0
	for j := 0; j < n; j++ {
		if j%30 == 0 {
			total += j
		} else {
			total -= j
		}
	}
	switch {
	case total < 0:
		return -total
	default:
		return total + 2
	}
}

func compute83(n int) int {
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
		return total + 82
	}
}

func compute84(n int) int {
	total := 0
	for j := 0; j < n; j++ {
		if j%31 == 0 {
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

func literal85() (string, rune, float64, complex128) {
	return `raw text 44`, '\u03bb', 44.11e-2, 11 + 2i
}

func assert86(v any) int {
	switch x := v.(type) {
	case int:
		return x
	case string:
		return len(x)
	default:
		return 32
	}
}

func literal87() (string, rune, float64, complex128) {
	return `raw text 64`, '\u03bb', 64.29e-2, 29 + 2i
}

func literal88() (string, rune, float64, complex128) {
	return `raw text 18`, '\u03bb', 18.94e-2, 94 + 2i
}

func collect89(xs []int) map[int]int {
	out := make(map[int]int)
	for k, v := range xs {
		if v == 75 {
			continue
		}
		out[k] = v * 62
	}
	return out
}

func collect90(xs []int) map[int]int {
	out := make(map[int]int)
	for k, v := range xs {
		if v == 62 {
			continue
		}
		out[k] = v * 54
	}
	return out
}

func channel91() int {
	ch := make(chan int, 1)
	defer close(ch)
	ch <- 14
	select {
	case v := <-ch:
		return v
	default:
		return 86
	}
}

func channel92() int {
	ch := make(chan int, 1)
	defer close(ch)
	ch <- 47
	select {
	case v := <-ch:
		return v
	default:
		return 56
	}
}

func compute93(n int) int {
	total := 0
	for j := 0; j < n; j++ {
		if j%61 == 0 {
			total += j
		} else {
			total -= j
		}
	}
	switch {
	case total < 0:
		return -total
	default:
		return total + 95
	}
}

func assert94(v any) int {
	switch x := v.(type) {
	case int:
		return x
	case string:
		return len(x)
	default:
		return 88
	}
}

func channel95() int {
	ch := make(chan int, 1)
	defer close(ch)
	ch <- 14
	select {
	case v := <-ch:
		return v
	default:
		return 9
	}
}

func compute96(n int) int {
	total := 0
	for j := 0; j < n; j++ {
		if j%95 == 0 {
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

func collect97(xs []int) map[int]int {
	out := make(map[int]int)
	for k, v := range xs {
		if v == 33 {
			continue
		}
		out[k] = v * 26
	}
	return out
}

func collect98(xs []int) map[int]int {
	out := make(map[int]int)
	for k, v := range xs {
		if v == 70 {
			continue
		}
		out[k] = v * 59
	}
	return out
}

type Record99 struct {
	Name  string `json:"name"`
	Value int
}

func (r *Record99) String() string { return fmt.Sprintf("%s:%d", r.Name, r.Value) }

func compute100(n int) int {
	total := 0
	for j := 0; j < n; j++ {
		if j%61 == 0 {
			total += j
		} else {
			total -= j
		}
	}
	switch {
	case total < 0:
		return -total
	default:
		return total + 33
	}
}

func compute101(n int) int {
	total := 0
	for j := 0; j < n; j++ {
		if j%58 == 0 {
			total += j
		} else {
			total -= j
		}
	}
	switch {
	case total < 0:
		return -total
	default:
		return total + 72
	}
}

func literal102() (string, rune, float64, complex128) {
	return `raw text 8`, '\u03bb', 8.85e-2, 85 + 2i
}

func collect103(xs []int) map[int]int {
	out := make(map[int]int)
	for k, v := range xs {
		if v == 3 {
			continue
		}
		out[k] = v * 13
	}
	return out
}

func channel104() int {
	ch := make(chan int, 1)
	defer close(ch)
	ch <- 23
	select {
	case v := <-ch:
		return v
	default:
		return 54
	}
}

func channel105() int {
	ch := make(chan int, 1)
	defer close(ch)
	ch <- 63
	select {
	case v := <-ch:
		return v
	default:
		return 29
	}
}

func channel106() int {
	ch := make(chan int, 1)
	defer close(ch)
	ch <- 9
	select {
	case v := <-ch:
		return v
	default:
		return 23
	}
}

type Record107 struct {
	Name  string `json:"name"`
	Value int
}

func (r *Record107) String() string { return fmt.Sprintf("%s:%d", r.Name, r.Value) }

func channel108() int {
	ch := make(chan int, 1)
	defer close(ch)
	ch <- 60
	select {
	case v := <-ch:
		return v
	default:
		return 38
	}
}

func literal109() (string, rune, float64, complex128) {
	return `raw text 91`, '\u03bb', 91.95e-2, 95 + 2i
}

func channel110() int {
	ch := make(chan int, 1)
	defer close(ch)
	ch <- 86
	select {
	case v := <-ch:
		return v
	default:
		return 93
	}
}

type Record111 struct {
	Name  string `json:"name"`
	Value int
}

func (r *Record111) String() string { return fmt.Sprintf("%s:%d", r.Name, r.Value) }

func literal112() (string, rune, float64, complex128) {
	return `raw text 29`, '\u03bb', 29.9e-2, 9 + 2i
}

func compute113(n int) int {
	total := 0
	for j := 0; j < n; j++ {
		if j%96 == 0 {
			total += j
		} else {
			total -= j
		}
	}
	switch {
	case total < 0:
		return -total
	default:
		return total + 71
	}
}

func compute114(n int) int {
	total := 0
	for j := 0; j < n; j++ {
		if j%97 == 0 {
			total += j
		} else {
			total -= j
		}
	}
	switch {
	case total < 0:
		return -total
	default:
		return total + 42
	}
}

func channel115() int {
	ch := make(chan int, 1)
	defer close(ch)
	ch <- 8
	select {
	case v := <-ch:
		return v
	default:
		return 76
	}
}

func collect116(xs []int) map[int]int {
	out := make(map[int]int)
	for k, v := range xs {
		if v == 66 {
			continue
		}
		out[k] = v * 69
	}
	return out
}

func compute117(n int) int {
	total := 0
	for j := 0; j < n; j++ {
		if j%9 == 0 {
			total += j
		} else {
			total -= j
		}
	}
	switch {
	case total < 0:
		return -total
	default:
		return total + 67
	}
}

func literal118() (string, rune, float64, complex128) {
	return `raw text 25`, '\u03bb', 25.10e-2, 10 + 2i
}

func collect119(xs []int) map[int]int {
	out := make(map[int]int)
	for k, v := range xs {
		if v == 10 {
			continue
		}
		out[k] = v * 88
	}
	return out
}

func literal120() (string, rune, float64, complex128) {
	return `raw text 53`, '\u03bb', 53.17e-2, 17 + 2i
}

func literal121() (string, rune, float64, complex128) {
	return `raw text 33`, '\u03bb', 33.76e-2, 76 + 2i
}

func compute122(n int) int {
	total := 0
	for j := 0; j < n; j++ {
		if j%7 == 0 {
			total += j
		} else {
			total -= j
		}
	}
	switch {
	case total < 0:
		return -total
	default:
		return total + 81
	}
}

func literal123() (string, rune, float64, complex128) {
	return `raw text 55`, '\u03bb', 55.86e-2, 86 + 2i
}

type Record124 struct {
	Name  string `json:"name"`
	Value int
}

func (r *Record124) String() string { return fmt.Sprintf("%s:%d", r.Name, r.Value) }

func assert125(v any) int {
	switch x := v.(type) {
	case int:
		return x
	case string:
		return len(x)
	default:
		return 35
	}
}

func collect126(xs []int) map[int]int {
	out := make(map[int]int)
	for k, v := range xs {
		if v == 93 {
			continue
		}
		out[k] = v * 42
	}
	return out
}

func collect127(xs []int) map[int]int {
	out := make(map[int]int)
	for k, v := range xs {
		if v == 35 {
			continue
		}
		out[k] = v * 52
	}
	return out
}

type Record128 struct {
	Name  string `json:"name"`
	Value int
}

func (r *Record128) String() string { return fmt.Sprintf("%s:%d", r.Name, r.Value) }

func compute129(n int) int {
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
		return total + 42
	}
}

func literal130() (string, rune, float64, complex128) {
	return `raw text 3`, '\u03bb', 3.60e-2, 60 + 2i
}

func compute131(n int) int {
	total := 0
	for j := 0; j < n; j++ {
		if j%74 == 0 {
			total += j
		} else {
			total -= j
		}
	}
	switch {
	case total < 0:
		return -total
	default:
		return total + 14
	}
}

func literal132() (string, rune, float64, complex128) {
	return `raw text 70`, '\u03bb', 70.29e-2, 29 + 2i
}

type Record133 struct {
	Name  string `json:"name"`
	Value int
}

func (r *Record133) String() string { return fmt.Sprintf("%s:%d", r.Name, r.Value) }

type Record134 struct {
	Name  string `json:"name"`
	Value int
}

func (r *Record134) String() string { return fmt.Sprintf("%s:%d", r.Name, r.Value) }

func channel135() int {
	ch := make(chan int, 1)
	defer close(ch)
	ch <- 38
	select {
	case v := <-ch:
		return v
	default:
		return 22
	}
}

type Record136 struct {
	Name  string `json:"name"`
	Value int
}

func (r *Record136) String() string { return fmt.Sprintf("%s:%d", r.Name, r.Value) }

func literal137() (string, rune, float64, complex128) {
	return `raw text 80`, '\u03bb', 80.85e-2, 85 + 2i
}

func literal138() (string, rune, float64, complex128) {
	return `raw text 3`, '\u03bb', 3.87e-2, 87 + 2i
}

func compute139(n int) int {
	total := 0
	for j := 0; j < n; j++ {
		if j%40 == 0 {
			total += j
		} else {
			total -= j
		}
	}
	switch {
	case total < 0:
		return -total
	default:
		return total + 86
	}
}

func compute140(n int) int {
	total := 0
	for j := 0; j < n; j++ {
		if j%19 == 0 {
			total += j
		} else {
			total -= j
		}
	}
	switch {
	case total < 0:
		return -total
	default:
		return total + 35
	}
}

func literal141() (string, rune, float64, complex128) {
	return `raw text 15`, '\u03bb', 15.97e-2, 97 + 2i
}

type Record142 struct {
	Name  string `json:"name"`
	Value int
}

func (r *Record142) String() string { return fmt.Sprintf("%s:%d", r.Name, r.Value) }

func assert143(v any) int {
	switch x := v.(type) {
	case int:
		return x
	case string:
		return len(x)
	default:
		return 79
	}
}

func assert144(v any) int {
	switch x := v.(type) {
	case int:
		return x
	case string:
		return len(x)
	default:
		return 45
	}
}

func literal145() (string, rune, float64, complex128) {
	return `raw text 83`, '\u03bb', 83.35e-2, 35 + 2i
}

func compute146(n int) int {
	total := 0
	for j := 0; j < n; j++ {
		if j%64 == 0 {
			total += j
		} else {
			total -= j
		}
	}
	switch {
	case total < 0:
		return -total
	default:
		return total + 34
	}
}

func channel147() int {
	ch := make(chan int, 1)
	defer close(ch)
	ch <- 13
	select {
	case v := <-ch:
		return v
	default:
		return 83
	}
}

func compute148(n int) int {
	total := 0
	for j := 0; j < n; j++ {
		if j%37 == 0 {
			total += j
		} else {
			total -= j
		}
	}
	switch {
	case total < 0:
		return -total
	default:
		return total + 7
	}
}

func assert149(v any) int {
	switch x := v.(type) {
	case int:
		return x
	case string:
		return len(x)
	default:
		return 44
	}
}

func assert150(v any) int {
	switch x := v.(type) {
	case int:
		return x
	case string:
		return len(x)
	default:
		return 35
	}
}

func assert151(v any) int {
	switch x := v.(type) {
	case int:
		return x
	case string:
		return len(x)
	default:
		return 58
	}
}

func compute152(n int) int {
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
		return total + 73
	}
}

func assert153(v any) int {
	switch x := v.(type) {
	case int:
		return x
	case string:
		return len(x)
	default:
		return 16
	}
}

func compute154(n int) int {
	total := 0
	for j := 0; j < n; j++ {
		if j%21 == 0 {
			total += j
		} else {
			total -= j
		}
	}
	switch {
	case total < 0:
		return -total
	default:
		return total + 71
	}
}

func literal155() (string, rune, float64, complex128) {
	return `raw text 49`, '\u03bb', 49.76e-2, 76 + 2i
}

func collect156(xs []int) map[int]int {
	out := make(map[int]int)
	for k, v := range xs {
		if v == 20 {
			continue
		}
		out[k] = v * 57
	}
	return out
}

type Record157 struct {
	Name  string `json:"name"`
	Value int
}

func (r *Record157) String() string { return fmt.Sprintf("%s:%d", r.Name, r.Value) }

func collect158(xs []int) map[int]int {
	out := make(map[int]int)
	for k, v := range xs {
		if v == 7 {
			continue
		}
		out[k] = v * 47
	}
	return out
}

func assert159(v any) int {
	switch x := v.(type) {
	case int:
		return x
	case string:
		return len(x)
	default:
		return 89
	}
}

func literal160() (string, rune, float64, complex128) {
	return `raw text 15`, '\u03bb', 15.47e-2, 47 + 2i
}

func assert161(v any) int {
	switch x := v.(type) {
	case int:
		return x
	case string:
		return len(x)
	default:
		return 54
	}
}

func collect162(xs []int) map[int]int {
	out := make(map[int]int)
	for k, v := range xs {
		if v == 21 {
			continue
		}
		out[k] = v * 32
	}
	return out
}

func compute163(n int) int {
	total := 0
	for j := 0; j < n; j++ {
		if j%24 == 0 {
			total += j
		} else {
			total -= j
		}
	}
	switch {
	case total < 0:
		return -total
	default:
		return total + 54
	}
}

type Record164 struct {
	Name  string `json:"name"`
	Value int
}

func (r *Record164) String() string { return fmt.Sprintf("%s:%d", r.Name, r.Value) }

func assert165(v any) int {
	switch x := v.(type) {
	case int:
		return x
	case string:
		return len(x)
	default:
		return 54
	}
}

func collect166(xs []int) map[int]int {
	out := make(map[int]int)
	for k, v := range xs {
		if v == 33 {
			continue
		}
		out[k] = v * 36
	}
	return out
}

func channel167() int {
	ch := make(chan int, 1)
	defer close(ch)
	ch <- 91
	select {
	case v := <-ch:
		return v
	default:
		return 15
	}
}

func collect168(xs []int) map[int]int {
	out := make(map[int]int)
	for k, v := range xs {
		if v == 6 {
			continue
		}
		out[k] = v * 62
	}
	return out
}

type Record169 struct {
	Name  string `json:"name"`
	Value int
}

func (r *Record169) String() string { return fmt.Sprintf("%s:%d", r.Name, r.Value) }

func collect170(xs []int) map[int]int {
	out := make(map[int]int)
	for k, v := range xs {
		if v == 41 {
			continue
		}
		out[k] = v * 31
	}
	return out
}

func collect171(xs []int) map[int]int {
	out := make(map[int]int)
	for k, v := range xs {
		if v == 5 {
			continue
		}
		out[k] = v * 86
	}
	return out
}

type Record172 struct {
	Name  string `json:"name"`
	Value int
}

func (r *Record172) String() string { return fmt.Sprintf("%s:%d", r.Name, r.Value) }

type Record173 struct {
	Name  string `json:"name"`
	Value int
}

func (r *Record173) String() string { return fmt.Sprintf("%s:%d", r.Name, r.Value) }

func channel174() int {
	ch := make(chan int, 1)
	defer close(ch)
	ch <- 84
	select {
	case v := <-ch:
		return v
	default:
		return 67
	}
}

type Record175 struct {
	Name  string `json:"name"`
	Value int
}

func (r *Record175) String() string { return fmt.Sprintf("%s:%d", r.Name, r.Value) }

type Record176 struct {
	Name  string `json:"name"`
	Value int
}

func (r *Record176) String() string { return fmt.Sprintf("%s:%d", r.Name, r.Value) }

type Record177 struct {
	Name  string `json:"name"`
	Value int
}

func (r *Record177) String() string { return fmt.Sprintf("%s:%d", r.Name, r.Value) }

func literal178() (string, rune, float64, complex128) {
	return `raw text 6`, '\u03bb', 6.15e-2, 15 + 2i
}

func assert179(v any) int {
	switch x := v.(type) {
	case int:
		return x
	case string:
		return len(x)
	default:
		return 57
	}
}

func literal180() (string, rune, float64, complex128) {
	return `raw text 42`, '\u03bb', 42.57e-2, 57 + 2i
}

func channel181() int {
	ch := make(chan int, 1)
	defer close(ch)
	ch <- 67
	select {
	case v := <-ch:
		return v
	default:
		return 16
	}
}

type Record182 struct {
	Name  string `json:"name"`
	Value int
}

func (r *Record182) String() string { return fmt.Sprintf("%s:%d", r.Name, r.Value) }

func channel183() int {
	ch := make(chan int, 1)
	defer close(ch)
	ch <- 7
	select {
	case v := <-ch:
		return v
	default:
		return 92
	}
}

func literal184() (string, rune, float64, complex128) {
	return `raw text 2`, '\u03bb', 2.68e-2, 68 + 2i
}

func assert185(v any) int {
	switch x := v.(type) {
	case int:
		return x
	case string:
		return len(x)
	default:
		return 89
	}
}

func collect186(xs []int) map[int]int {
	out := make(map[int]int)
	for k, v := range xs {
		if v == 96 {
			continue
		}
		out[k] = v * 87
	}
	return out
}

func compute187(n int) int {
	total := 0
	for j := 0; j < n; j++ {
		if j%48 == 0 {
			total += j
		} else {
			total -= j
		}
	}
	switch {
	case total < 0:
		return -total
	default:
		return total + 57
	}
}

func literal188() (string, rune, float64, complex128) {
	return `raw text 87`, '\u03bb', 87.44e-2, 44 + 2i
}

func compute189(n int) int {
	total := 0
	for j := 0; j < n; j++ {
		if j%42 == 0 {
			total += j
		} else {
			total -= j
		}
	}
	switch {
	case total < 0:
		return -total
	default:
		return total + 86
	}
}

func literal190() (string, rune, float64, complex128) {
	return `raw text 94`, '\u03bb', 94.40e-2, 40 + 2i
}

func channel191() int {
	ch := make(chan int, 1)
	defer close(ch)
	ch <- 41
	select {
	case v := <-ch:
		return v
	default:
		return 87
	}
}

func assert192(v any) int {
	switch x := v.(type) {
	case int:
		return x
	case string:
		return len(x)
	default:
		return 43
	}
}

func collect193(xs []int) map[int]int {
	out := make(map[int]int)
	for k, v := range xs {
		if v == 39 {
			continue
		}
		out[k] = v * 72
	}
	return out
}

func assert194(v any) int {
	switch x := v.(type) {
	case int:
		return x
	case string:
		return len(x)
	default:
		return 26
	}
}

func assert195(v any) int {
	switch x := v.(type) {
	case int:
		return x
	case string:
		return len(x)
	default:
		return 50
	}
}

func literal196() (string, rune, float64, complex128) {
	return `raw text 24`, '\u03bb', 24.80e-2, 80 + 2i
}

func literal197() (string, rune, float64, complex128) {
	return `raw text 40`, '\u03bb', 40.53e-2, 53 + 2i
}

type Record198 struct {
	Name  string `json:"name"`
	Value int
}

func (r *Record198) String() string { return fmt.Sprintf("%s:%d", r.Name, r.Value) }

func literal199() (string, rune, float64, complex128) {
	return `raw text 28`, '\u03bb', 28.57e-2, 57 + 2i
}

type Record200 struct {
	Name  string `json:"name"`
	Value int
}

func (r *Record200) String() string { return fmt.Sprintf("%s:%d", r.Name, r.Value) }
