
import createShortestCycleModule from "./shortest_cycle.js";

const Module = await createShortestCycleModule();

const verticesInput = document.getElementById("vertices");
const edgesInput = document.getElementById("edges");
const calculateButton = document.getElementById("calculate");
const resetButton = document.getElementById("reset");

const graphContainer = document.getElementById("graph-container");
const resultContainer = document.getElementById("result");


function readGraph() {

    const n = Number(verticesInput.value);

    if (!Number.isInteger(n) || n < 1 || n > 100) {
        throw new Error("Enter a number of vertices between 1 and 100.");
    }

    const matrix = Array.from(
        { length: n },
        () => Array(n).fill(0)
    );

    const lines = edgesInput.value
        .trim()
        .split("\n")
        .filter(line => line.trim() !== "");

    const seenEdges = new Set();

    for (const line of lines) {

        const values = line.trim().split(/\s+/);

        if (values.length !== 2) {
            throw new Error("Each edge must contain exactly two vertices.");
        }

        const u = Number(values[0]);
        const v = Number(values[1]);

        if (
            !Number.isInteger(u) ||
            !Number.isInteger(v) ||
            u < 0 || u >= n ||
            v < 0 || v >= n ||
            u === v
        ) {
            throw new Error(`Invalid edge: ${line}`);
        }

        const key = `${Math.min(u, v)}-${Math.max(u, v)}`;

        if (seenEdges.has(key)) {
            throw new Error(`Duplicate edge: ${line}`);
        }

        seenEdges.add(key);

        matrix[u][v] = 1;
        matrix[v][u] = 1;
    }

    return { n, matrix };
}


function calculateCycle(n, matrix) {

    const flatGraph = matrix.flat();

    const graphBytes = flatGraph.length * 4;
    const cycleBytes = n * 4;

    const graphPointer = Module._malloc(graphBytes);
    const cyclePointer = Module._malloc(cycleBytes);

    if (!graphPointer || !cyclePointer) {
        if (graphPointer) Module._free(graphPointer);
        if (cyclePointer) Module._free(cyclePointer);

        throw new Error("Unable to allocate memory.");
    }

    try {

        const graphOffset = graphPointer / 4;
        const cycleOffset = cyclePointer / 4;

        Module.HEAP32.set(flatGraph, graphOffset);

        const length = Module._solve_graph(
            n,
            graphPointer,
            cyclePointer
        );

        if (length === 0) {
            return null;
        }

        const cycle = Array.from(
            Module.HEAP32.slice(
                cycleOffset,
                cycleOffset + length
            )
        );

        return { length, cycle };

    } finally {

        Module._free(graphPointer);
        Module._free(cyclePointer);

    }
}


function drawGraph(n, matrix, cycle = []) {

    const width = 500;
    const height = 300;
    const centerX = width / 2;
    const centerY = height / 2;

    const radius = Math.min(width, height) * 0.36;

    const positions = [];

    for (let i = 0; i < n; i++) {

        const angle = (2 * Math.PI * i / n) - Math.PI / 2;

        positions.push({
            x: centerX + radius * Math.cos(angle),
            y: centerY + radius * Math.sin(angle)
        });
    }

    const cycleEdges = new Set();

    if (cycle) {
        for (let i = 0; i < cycle.length; i++) {

            const u = cycle[i];
            const v = cycle[(i + 1) % cycle.length];

            cycleEdges.add(`${Math.min(u, v)}-${Math.max(u, v)}`);
        }
    }

    let svg = `
        <svg viewBox="0 0 ${width} ${height}"
             xmlns="http://www.w3.org/2000/svg">
    `;

    // Draw edges
    for (let u = 0; u < n; u++) {
        for (let v = u + 1; v < n; v++) {

            if (matrix[u][v] !== 1) continue;

            const key = `${u}-${v}`;
            const highlighted = cycleEdges.has(key);

            svg += `
                <line
                    x1="${positions[u].x}"
                    y1="${positions[u].y}"
                    x2="${positions[v].x}"
                    y2="${positions[v].y}"
                    stroke="${highlighted ? '#e67e22' : '#b9c5d5'}"
                    stroke-width="${highlighted ? 4 : 2}"
                />
            `;
        }
    }

    // Draw vertices
    for (let i = 0; i < n; i++) {

        const point = positions[i];

        svg += `
            <circle
                cx="${point.x}"
                cy="${point.y}"
                r="17"
                fill="#315c9b"
                stroke="white"
                stroke-width="2"
            />

            <text
                x="${point.x}"
                y="${point.y + 5}"
                text-anchor="middle"
                font-size="13"
                fill="white"
                font-weight="bold"
            >${i}</text>
        `;
    }

    svg += "</svg>";

    graphContainer.innerHTML = svg;
}


calculateButton.addEventListener("click", () => {

    try {

        const { n, matrix } = readGraph();

        const result = calculateCycle(n, matrix);

        if (result === null) {

            resultContainer.innerHTML = `
                <p class="result-error">
                    No cycle was found in this graph.
                </p>
            `;

            drawGraph(n, matrix);

        } else {

            const cycleText = [...result.cycle, result.cycle[0]]
                .join(" → ");

            resultContainer.innerHTML = `
                <p class="result-success">
                    Shortest cycle found!
                </p>

                <p>Cycle length: ${result.length}</p>

                <p>Shortest cycle: ${cycleText}</p>

                <p>Time complexity: O(V³ + V² × E)</p>

                <p>Space complexity: O(V²)</p>
            `;

            drawGraph(n, matrix, result.cycle);
        }

    } catch (error) {

        resultContainer.innerHTML = `
            <p class="result-error">
                ${error.message}
            </p>
        `;

        graphContainer.innerHTML = `
            <p class="placeholder">
                Correct the input to display the graph.
            </p>
        `;
    }
});


resetButton.addEventListener("click", () => {

    verticesInput.value = 5;
    edgesInput.value = "";

    graphContainer.innerHTML = `
        <p class="placeholder">
            Your graph will appear here.
        </p>
    `;

    resultContainer.innerHTML = `
        <p>Enter a graph and click Find Shortest Cycle.</p>
    `;
});
