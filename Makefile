CC       = gcc
CFLAGS = -Wall -Wextra -Werror -std=c11 -g -Isrc
LDLIBS   = -lm
BUILD    = build

LIB_SRC  = src/graph.c src/dijkstra.c src/heap.c src/astar.c
LIB_HDR  = src/graph.h src/dijkstra.h src/heap.h src/astar.h

VRP_SRC  = src/vrp.c src/cvrplib.c
VRP_HDR  = src/vrp.h src/cvrplib.h

LRO           = $(BUILD)/lro
BENCH        = $(BUILD)/bench
BENCH_CFLAGS = -Wall -Wextra -Werror -std=c11 -O2 -Isrc
BENCH_SRC    = $(LIB_SRC) $(VRP_SRC) src/distance_matrix.c src/points.c src/rng.c src/tsp.c src/tsplib.c
TEST_GRAPH    = $(BUILD)/test_graph
TEST_DIJKSTRA = $(BUILD)/test_dijkstra
TEST_HEAP     = $(BUILD)/test_heap
TEST_RNG      = $(BUILD)/test_rng
TEST_ORACLE   = $(BUILD)/test_oracle
TEST_EXPECTED = $(BUILD)/test_expected
TEST_DISTANCE_MATRIX = $(BUILD)/test_distance_matrix
TEST_POINTS   = $(BUILD)/test_points
TEST_ASTAR    = $(BUILD)/test_astar
TEST_TSP      = $(BUILD)/test_tsp
TEST_VRP      = $(BUILD)/test_vrp
TEST_BINS     = $(TEST_GRAPH) $(TEST_DIJKSTRA) $(TEST_HEAP) $(TEST_RNG) $(TEST_ORACLE) $(TEST_EXPECTED) $(TEST_DISTANCE_MATRIX) $(TEST_POINTS) $(TEST_ASTAR) $(TEST_TSP) $(TEST_VRP)

all: $(LRO) $(TEST_BINS) $(BENCH)

$(BUILD):
	mkdir -p $(BUILD)

LRO_SRC  = src/distance_matrix.c src/points.c src/rng.c src/tsp.c
LRO_HDR  = src/distance_matrix.h src/points.h src/rng.h src/tsp.h

# lro en -O2 : les temps affichés en démo sont comparables aux benchmarks ;
# -g reste pour valgrind.
$(LRO): src/main.c $(LIB_SRC) $(VRP_SRC) $(LRO_SRC) $(LIB_HDR) $(VRP_HDR) $(LRO_HDR) | $(BUILD)
	$(CC) $(CFLAGS) -O2 -Isrc -o $@ src/main.c $(LIB_SRC) $(VRP_SRC) $(LRO_SRC) $(LDLIBS)

$(TEST_GRAPH): src/graph.c tests/test_graph.c src/graph.h | $(BUILD)
	$(CC) $(CFLAGS) -Isrc -o $@ src/graph.c tests/test_graph.c

$(TEST_DIJKSTRA): $(LIB_SRC) tests/test_dijkstra.c $(LIB_HDR) | $(BUILD)
	$(CC) $(CFLAGS) -Isrc -o $@ $(LIB_SRC) tests/test_dijkstra.c $(LDLIBS)

$(TEST_HEAP): src/heap.c src/rng.c tests/test_heap.c src/heap.h src/rng.h | $(BUILD)
	$(CC) $(CFLAGS) -Isrc -o $@ src/heap.c src/rng.c tests/test_heap.c

$(TEST_RNG): src/rng.c tests/test_rng.c src/rng.h | $(BUILD)
	$(CC) $(CFLAGS) -Isrc -o $@ src/rng.c tests/test_rng.c

$(TEST_ORACLE): $(LIB_SRC) src/rng.c tests/test_oracle.c $(LIB_HDR) src/rng.h | $(BUILD)
	$(CC) $(CFLAGS) -Isrc -o $@ $(LIB_SRC) src/rng.c tests/test_oracle.c $(LDLIBS)

$(TEST_EXPECTED): $(LIB_SRC) tests/test_expected.c $(LIB_HDR) | $(BUILD)
	$(CC) $(CFLAGS) -Isrc -o $@ $(LIB_SRC) tests/test_expected.c $(LDLIBS)

$(TEST_DISTANCE_MATRIX): $(LIB_SRC) src/distance_matrix.c tests/test_distance_matrix.c $(LIB_HDR) src/distance_matrix.h | $(BUILD)
	$(CC) $(CFLAGS) -Isrc -o $@ $(LIB_SRC) src/distance_matrix.c tests/test_distance_matrix.c $(LDLIBS)

$(TEST_POINTS): src/graph.c src/points.c src/rng.c tests/test_points.c src/graph.h src/points.h src/rng.h | $(BUILD)
	$(CC) $(CFLAGS) -Isrc -o $@ src/graph.c src/points.c src/rng.c tests/test_points.c $(LDLIBS)

$(TEST_ASTAR): $(LIB_SRC) src/rng.c tests/test_astar.c $(LIB_HDR) src/rng.h | $(BUILD)
	$(CC) $(CFLAGS) -Isrc -o $@ $(LIB_SRC) src/rng.c tests/test_astar.c $(LDLIBS)

$(TEST_TSP): $(LIB_SRC) src/distance_matrix.c src/tsp.c src/tsplib.c src/rng.c tests/test_tsp.c $(LIB_HDR) src/distance_matrix.h src/tsp.h src/tsplib.h src/rng.h | $(BUILD)
	$(CC) $(CFLAGS) -Isrc -o $@ $(LIB_SRC) src/distance_matrix.c src/tsp.c src/tsplib.c src/rng.c tests/test_tsp.c $(LDLIBS)

$(TEST_VRP): $(LIB_SRC) $(VRP_SRC) src/distance_matrix.c src/rng.c tests/test_vrp.c $(LIB_HDR) $(VRP_HDR) src/distance_matrix.h src/rng.h | $(BUILD)
	$(CC) $(CFLAGS) -Isrc -o $@ $(LIB_SRC) $(VRP_SRC) src/distance_matrix.c src/rng.c tests/test_vrp.c $(LDLIBS)

# Benchmarks : -O2 et pas -g (protocole). make test les compile seulement ;
# benchmarks/run.sh les lance.

$(BENCH): benchmarks/bench.c $(BENCH_SRC) $(LIB_HDR) $(VRP_HDR) $(LRO_HDR) src/tsplib.h Makefile | $(BUILD)
	$(CC) $(BENCH_CFLAGS) -o $@ benchmarks/bench.c $(BENCH_SRC) $(LDLIBS)

test: $(LRO) $(TEST_BINS) $(BENCH)
	./$(TEST_GRAPH)
	./$(TEST_DIJKSTRA)
	./$(TEST_HEAP)
	./$(TEST_RNG)
	./$(TEST_ORACLE)
	./$(TEST_EXPECTED)
	./$(TEST_DISTANCE_MATRIX)
	./$(TEST_POINTS)
	./$(TEST_ASTAR)
	./$(TEST_TSP)
	./$(TEST_VRP)
	./$(LRO) path data/toy/toy1.csv 0 4 | grep -q "distance = 7.00"
	./$(LRO) path data/toy/toy1.csv 0 4 --astar data/toy/toy1_nodes.csv | grep -q "distance = 7.00"
	./$(LRO) tsp data/osm/lyon_500 --points 8 --seed 42 | grep -q "optimum"
	./$(LRO) cvrp data/osm/lyon_500 --points 20 --capacity 60 --seed 42 | grep -q "or_opt"
	./$(LRO) tsp data/osm/lyon_500 --points 5 --export $(BUILD)/export_test.csv >/dev/null
	head -n 1 $(BUILD)/export_test.csv | grep -q "^couche,ordre,noeud$$"
	! ./$(LRO) tsp data/osm/lyon_500 --points 5 --export /dev/full >/dev/null 2>&1
	! ./$(LRO) cvrp data/osm/lyon_500 --points 3 --points 4 2>/dev/null
	! ./$(LRO) cvrp data/osm/lyon_500 --points 3 --seed -3 2>/dev/null
	! ./$(LRO) cvrp data/osm/lyon_500 --points 3 --capacity 9 2>/dev/null
	@echo "=> test CLI : OK"

clean:
	rm -rf $(BUILD)

.PHONY: all test clean
