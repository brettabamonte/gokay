
package main

import (
	"crypto/rand"
	"encoding/hex"
	"fmt"
	"math/big"
	"strings"
	"time"
)

// Task represents a unit of work processed by the worker pool.
type Task struct {
	ID        string
	Payload   string
	CreatedAt time.Time
	Attempts  int
}

// Result holds the outcome of executing a Task.
type Result struct {
	TaskID      string
	Output      string
	Duration    time.Duration
	CompletedAt time.Time
}

// generateRandomID creates a cryptographically random hex identifier.
func generateRandomID(byteLength int) (string, error) {
	bytes := make([]byte, byteLength)
	if _, err := rand.Read(bytes); err != nil {
		return "", fmt.Errorf("failed to read random bytes: %w", err)
	}
	return hex.EncodeToString(bytes), nil
}

// randomDelay returns a simulated processing duration between minMs and maxMs.
func randomDelay(minMs, maxMs int64) time.Duration {
	diff := big.NewInt(maxMs - minMs + 1)
	n, err := rand.Int(rand.Reader, diff)
	if err != nil {
		return time.Duration(minMs) * time.Millisecond
	}
	return time.Duration(minMs+n.Int64()) * time.Millisecond
}

// processTask simulates performing work on a given Task and returns a Result.
func processTask(t Task) Result {
	start := time.Now()
	delay := randomDelay(25, 120)
	time.Sleep(delay)

	transformed := strings.ToUpper(strings.TrimSpace(t.Payload))
	summary := fmt.Sprintf("Processed[%s]: %s (attempts=%d)", t.ID[:8], transformed, t.Attempts+1)

	return Result{
		TaskID:      t.ID,
		Output:      summary,
		Duration:    time.Since(start),
		CompletedAt: time.Now(),
	}
}

func main() {
	samplePayloads := []string{
		"initialize telemetry stream",
		"sync distributed cache nodes",
		"validate configuration schema",
		"archive expired session logs",
		"compute daily aggregation metrics",
	}

	fmt.Println("Starting random Go task processor...")
	for i, payload := range samplePayloads {
		id, err := generateRandomID(16)
		if err != nil {
			fmt.Printf("Error generating ID for task %d: %v\n", i, err)
			continue
		}

		task := Task{
			ID:        id,
			Payload:   payload,
			CreatedAt: time.Now(),
			Attempts:  0,
		}

		res := processTask(task)
		fmt.Printf("[%s] %s (took %v)\n", res.CompletedAt.Format(time.RFC3339), res.Output, res.Duration)
	}
	fmt.Println("All tasks completed successfully.")
}
