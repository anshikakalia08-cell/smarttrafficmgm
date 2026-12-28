
const API = "https://smarttrafficmgm.onrender.com";
/* =====================================
   COMMON FUNCTIONS
===================================== */

const $ = (id) => document.getElementById(id);

function showToast(message) {
    const toast = $("toast");

    if (!toast) return;

    toast.textContent = message;
    toast.style.display = "block";

    setTimeout(() => {
        toast.style.display = "none";
    }, 3000);
}

function escapeHTML(value) {
    return String(value ?? "").replace(/[&<>"']/g, char => ({
        "&": "&amp;",
        "<": "&lt;",
        ">": "&gt;",
        '"': "&quot;",
        "'": "&#39;"
    })[char]);
}

async function apiRequest(endpoint) {
    try {
        const response = await fetch(API + endpoint);
        const data = await response.json();

        if (!response.ok || data.success === false) {
            throw new Error(data.message || "Request failed");
        }

        return data;

    } catch (error) {
        console.error("API Error:", error);
        throw error;
    }
}

function getValue(id) {
    return $(id)?.value.trim() ?? "";
}

function showError(elementId, message) {
    const element = $(elementId);

    if (element) {
        element.textContent = message;
    }
}

function setLoading(elementId, message = "Loading...") {
    const element = $(elementId);

    if (element) {
        element.textContent = message;
    }
}


/* =====================================
   DATE AND DASHBOARD
===================================== */

function displayDate() {
    const dateElement = $("currentDate");

    if (dateElement) {
        dateElement.textContent = new Date().toLocaleDateString(
            "en-IN",
            {
                day: "numeric",
                month: "long",
                year: "numeric"
            }
        );
    }
}


async function loadDashboardStats() {
    try {
        const [vehicles, signals, emergency, roads] =
            await Promise.all([
                apiRequest("/api/vehicle/list"),
                apiRequest("/api/signal/list"),
                apiRequest("/api/emergency/list"),
                apiRequest("/api/road/list")
            ]);

        $("totalVehicles").textContent =
            (vehicles.vehicles || []).length;

        $("totalSignals").textContent =
            (signals.queue || []).length;

        $("totalEmergency").textContent =
            (emergency.emergency || []).length;

        $("totalJunctions").textContent =
            roads.vertices ?? 0;

    } catch (error) {
        console.error("Dashboard statistics:", error);
    }
}


/* =====================================
   1. VEHICLE MANAGEMENT
   DATA STRUCTURE: LINKED LIST
===================================== */

async function loadVehicles() {
    const table = $("vehicleTableBody");

    if (!table) return;

    table.innerHTML =
        `<tr><td colspan="4">Loading vehicles...</td></tr>`;

    try {
        const data = await apiRequest("/api/vehicle/list");
        const vehicles = data.vehicles || [];

        if (vehicles.length === 0) {
            table.innerHTML =
                `<tr><td colspan="4">No vehicles registered yet.</td></tr>`;
            return;
        }

        table.innerHTML = vehicles.map(vehicle => `
            <tr>
                <td>${escapeHTML(vehicle.id)}</td>
                <td>${escapeHTML(vehicle.number)}</td>
                <td>${escapeHTML(vehicle.type)}</td>
                <td>
                    <button
                        class="delete-btn"
                        data-delete-vehicle="${escapeHTML(vehicle.id)}">
                        Delete
                    </button>
                </td>
            </tr>
        `).join("");

    } catch (error) {
        table.innerHTML =
            `<tr><td colspan="4">Unable to load vehicles. Check backend.</td></tr>`;
    }
}


// ADD VEHICLE

$("vehicleForm")?.addEventListener("submit", async function (event) {
    event.preventDefault();

    const id = getValue("vehicleId");
    const number = getValue("vehicleNumber");
    const type = getValue("vehicleType");

    if (!id || !number || !type) {
        showToast("Please fill all vehicle details.");
        return;
    }

    try {
        const params = new URLSearchParams({
            id,
            number,
            type
        });

        const result = await apiRequest(
            "/api/vehicle/add?" + params.toString()
        );

        showToast(result.message || "Vehicle added successfully!");

        this.reset();

        await loadVehicles();
        await loadBST();
        await loadDashboardStats();

    } catch (error) {
        showToast(error.message || "Unable to add vehicle.");
    }
});


// SEARCH VEHICLE

$("vehicleSearchForm")?.addEventListener("submit", async function (event) {
    event.preventDefault();

    const id = getValue("searchVehicleId");

    if (!id) {
        showToast("Enter a Vehicle ID.");
        return;
    }

    showError("vehicleSearchResult", "Searching...");

    try {
        const result = await apiRequest(
            "/api/vehicle/search?id=" + encodeURIComponent(id)
        );

        showError(
            "vehicleSearchResult",
            JSON.stringify(result, null, 2)
        );

    } catch (error) {
        showError(
            "vehicleSearchResult",
            error.message || "Vehicle not found."
        );
    }
});


// DELETE VEHICLE

document.addEventListener("click", async function (event) {
    const button = event.target.closest("[data-delete-vehicle]");

    if (!button) return;

    const id = button.dataset.deleteVehicle;

    if (!confirm("Are you sure you want to delete this vehicle?")) {
        return;
    }

    try {
        const result = await apiRequest(
            "/api/vehicle/delete?id=" + encodeURIComponent(id)
        );

        showToast(result.message || "Vehicle deleted successfully!");

        await loadVehicles();
        await loadSignals();
        await loadEmergency();
        await loadBST();
        await loadDashboardStats();

    } catch (error) {
        showToast(error.message || "Unable to delete vehicle.");
    }
});


// REFRESH VEHICLES

$("refreshVehiclesBtn")?.addEventListener("click", async function () {
    await loadVehicles();
    showToast("Vehicle list refreshed.");
});


/* =====================================
   2. TRAFFIC SIGNAL MANAGEMENT
   DATA STRUCTURE: CIRCULAR QUEUE
===================================== */

async function loadSignals() {
    const table = $("signalTableBody");

    if (!table) return;

    table.innerHTML =
        `<tr><td colspan="2">Loading queue...</td></tr>`;

    try {
        const data = await apiRequest("/api/signal/list");
        const queue = data.queue || [];

        if (queue.length === 0) {
            table.innerHTML =
                `<tr><td colspan="2">No vehicles waiting at the signal.</td></tr>`;
            return;
        }

        table.innerHTML = queue.map((id, index) => `
            <tr>
                <td>${index + 1}</td>
                <td>${escapeHTML(id)}</td>
            </tr>
        `).join("");

    } catch (error) {
        table.innerHTML =
            `<tr><td colspan="2">Unable to load signal queue.</td></tr>`;
    }
}


// ADD VEHICLE TO SIGNAL QUEUE

$("signalForm")?.addEventListener("submit", async function (event) {
    event.preventDefault();

    const id = getValue("signalVehicleId");

    if (!id) {
        showToast("Enter a registered Vehicle ID.");
        return;
    }

    try {
        const result = await apiRequest(
            "/api/signal/add?id=" + encodeURIComponent(id)
        );

        showToast(result.message || "Vehicle added to signal queue!");

        this.reset();

        await loadSignals();
        await loadDashboardStats();

    } catch (error) {
        showToast(error.message || "Unable to add vehicle to queue.");
    }
});


// PROCESS NEXT VEHICLE

$("processSignalBtn")?.addEventListener("click", async function () {
    try {
        const result = await apiRequest("/api/signal/process");

        showToast(result.message || "Next vehicle processed.");

        await loadSignals();
        await loadDashboardStats();

    } catch (error) {
        showToast(error.message || "Unable to process signal queue.");
    }
});


// REFRESH SIGNAL QUEUE

$("refreshSignalBtn")?.addEventListener("click", async function () {
    await loadSignals();
    showToast("Signal queue refreshed.");
});


/* =====================================
   3. EMERGENCY VEHICLE MANAGEMENT
   DATA STRUCTURE: MIN HEAP
===================================== */

async function loadEmergency() {
    const table = $("emergencyTableBody");

    if (!table) return;

    table.innerHTML =
        `<tr><td colspan="2">Loading emergency queue...</td></tr>`;

    try {
        const data = await apiRequest("/api/emergency/list");

        const emergency = [...(data.emergency || [])];

        // Display highest priority first.
        emergency.sort((a, b) => a.priority - b.priority);

        if (emergency.length === 0) {
            table.innerHTML =
                `<tr><td colspan="2">No emergency vehicles waiting.</td></tr>`;
            return;
        }

        table.innerHTML = emergency.map(vehicle => `
            <tr>
                <td>${escapeHTML(vehicle.id)}</td>
                <td>${escapeHTML(vehicle.priority)}</td>
            </tr>
        `).join("");

    } catch (error) {
        table.innerHTML =
            `<tr><td colspan="2">Unable to load emergency queue.</td></tr>`;
    }
}


// ADD EMERGENCY VEHICLE

$("emergencyForm")?.addEventListener("submit", async function (event) {
    event.preventDefault();

    const id = getValue("emergencyVehicleId");
    const priority = getValue("emergencyPriority");

    if (!id || !priority) {
        showToast("Enter vehicle ID and priority.");
        return;
    }

    try {
        const params = new URLSearchParams({
            id,
            priority
        });

        const result = await apiRequest(
            "/api/emergency/add?" + params.toString()
        );

        showToast(
            result.message || "Emergency vehicle added successfully!"
        );

        this.reset();

        await loadEmergency();
        await loadDashboardStats();

    } catch (error) {
        showToast(error.message || "Unable to add emergency vehicle.");
    }
});


// PROCESS HIGHEST PRIORITY VEHICLE

$("processEmergencyBtn")?.addEventListener("click", async function () {
    try {
        const result = await apiRequest("/api/emergency/process");

        showToast(
            result.message || "Highest priority emergency vehicle processed."
        );

        await loadEmergency();
        await loadDashboardStats();

    } catch (error) {
        showToast(error.message || "Unable to process emergency vehicle.");
    }
});


// REFRESH EMERGENCY QUEUE

$("refreshEmergencyBtn")?.addEventListener("click", async function () {
    await loadEmergency();
    showToast("Emergency queue refreshed.");
});


/* =====================================
   4. VEHICLE SEARCHING
   DATA STRUCTURE: BINARY SEARCH TREE
===================================== */

async function loadBST() {
    const table = $("bstTableBody");

    if (!table) return;

    table.innerHTML =
        `<tr><td>Loading BST records...</td></tr>`;

    try {
        const data = await apiRequest("/api/bst/list");
        const ids = data.ids || [];

        if (ids.length === 0) {
            table.innerHTML =
                `<tr><td>No vehicle IDs available in BST.</td></tr>`;
            return;
        }

        table.innerHTML = ids.map(id => `
            <tr>
                <td>${escapeHTML(id)}</td>
            </tr>
        `).join("");

    } catch (error) {
        table.innerHTML =
            `<tr><td>Unable to load BST records.</td></tr>`;
    }
}


// INSERT ID INTO BST

$("bstInsertForm")?.addEventListener("submit", async function (event) {
    event.preventDefault();

    const id = getValue("bstVehicleId");

    if (!id) {
        showToast("Enter a Vehicle ID.");
        return;
    }

    try {
        const result = await apiRequest(
            "/api/bst/add?id=" + encodeURIComponent(id)
        );

        showToast(result.message || "Vehicle ID inserted into BST!");

        this.reset();

        await loadBST();

    } catch (error) {
        showToast(error.message || "Unable to insert ID.");
    }
});


// SEARCH BST

$("bstSearchForm")?.addEventListener("submit", async function (event) {
    event.preventDefault();

    const id = getValue("bstSearchId");

    if (!id) {
        showToast("Enter a Vehicle ID.");
        return;
    }

    showError("bstSearchResult", "Searching in Binary Search Tree...");

    try {
        const result = await apiRequest(
            "/api/bst/search?id=" + encodeURIComponent(id)
        );

        if (result.found === true) {
            showError(
                "bstSearchResult",
                "Vehicle ID " + id + " found in Binary Search Tree."
            );
        } else {
            showError(
                "bstSearchResult",
                "Vehicle ID " + id + " not found in Binary Search Tree."
            );
        }

    } catch (error) {
        showError("bstSearchResult", error.message || "BST search failed.");
    }
});


// REFRESH BST

$("refreshBstBtn")?.addEventListener("click", async function () {
    await loadBST();
    showToast("BST records refreshed.");
});


/* =====================================
   5. ROAD NETWORK MANAGEMENT
   DATA STRUCTURE: GRAPH
===================================== */

async function loadRoads() {
    const display = $("roadMatrixDisplay");

    if (!display) return;

    display.textContent = "Loading road network...";

    try {
        const data = await apiRequest("/api/road/list");

        const vertices = Number(data.vertices || 0);
        const matrix = data.matrix || [];

        if (vertices === 0) {
            display.textContent =
                "No road connections available. Add a road to begin.";
            return;
        }

        let html = `
            <table>
                <thead>
                    <tr>
                        <th>Junction</th>
        `;

        for (let i = 0; i < vertices; i++) {
            html += `<th>${i}</th>`;
        }

        html += `
                    </tr>
                </thead>
                <tbody>
        `;

        for (let i = 0; i < vertices; i++) {
            html += `<tr><th>${i}</th>`;

            for (let j = 0; j < vertices; j++) {
                const distance = Number(matrix[i]?.[j] ?? 0);

                let value = distance;

                if (i !== j && distance === 0) {
                    value = "—";
                }

                html += `<td>${escapeHTML(value)}</td>`;
            }

            html += `</tr>`;
        }

        html += `
                </tbody>
            </table>
            <p class="helper-text">
                Matrix represents the distance between connected junctions.
                A dash means no direct road connection.
            </p>
        `;

        display.innerHTML = html;

    } catch (error) {
        display.textContent = "Unable to load road network.";
    }
}


// ADD ROAD CONNECTION

$("roadForm")?.addEventListener("submit", async function (event) {
    event.preventDefault();

    const a = getValue("roadStart");
    const b = getValue("roadEnd");
    const distance = getValue("roadDistance");

    if (a === "" || b === "" || distance === "") {
        showToast("Please enter all road details.");
        return;
    }

    if (
        Number(a) < 0 || Number(a) > 9 ||
        Number(b) < 0 || Number(b) > 9
    ) {
        showToast("Junction numbers must be between 0 and 9.");
        return;
    }

    if (a === b) {
        showToast("Starting and ending junction cannot be the same.");
        return;
    }

    if (Number(distance) <= 0) {
        showToast("Distance must be greater than zero.");
        return;
    }

    try {
        const params = new URLSearchParams({
            a,
            b,
            distance
        });

        const result = await apiRequest(
            "/api/road/add?" + params.toString()
        );

        showToast(result.message || "Road connection added!");

        this.reset();

        await loadRoads();
        await loadDashboardStats();

    } catch (error) {
        showToast(error.message || "Unable to add road.");
    }
});


// REFRESH ROAD NETWORK

$("refreshRoadBtn")?.addEventListener("click", async function () {
    await loadRoads();
    showToast("Road network refreshed.");
});


/* =====================================
   6. SHORTEST ROUTE
   ALGORITHM: DIJKSTRA
===================================== */

$("routeForm")?.addEventListener("submit", async function (event) {
    event.preventDefault();

    const source = getValue("routeSource");
    const destination = getValue("routeDestination");

    if (source === "" || destination === "") {
        showToast("Enter source and destination.");
        return;
    }

    if (
        Number(source) < 0 || Number(source) > 9 ||
        Number(destination) < 0 || Number(destination) > 9
    ) {
        showToast("Junction numbers must be between 0 and 9.");
        return;
    }

    const resultBox = $("routeResult");

    resultBox.textContent = "Calculating shortest distance...";

    try {
        const params = new URLSearchParams({
            source,
            destination
        });

        const result = await apiRequest(
            "/api/route/shortest?" + params.toString()
        );

        resultBox.innerHTML = `
            <h3>Shortest Route Result</h3>
            <p><strong>Source Junction:</strong> ${escapeHTML(result.source)}</p>
            <p><strong>Destination Junction:</strong> ${escapeHTML(result.destination)}</p>
            <p><strong>Shortest Distance:</strong> ${escapeHTML(result.distance)}</p>
            <p>Calculated using Dijkstra's Algorithm.</p>
        `;

    } catch (error) {
        resultBox.textContent =
            error.message || "Unable to calculate shortest route.";
    }
});


/* =====================================
   MODULE NAVIGATION
===================================== */

const moduleSections = {
    "Vehicle Management": "vehicleWorkspace",
    "Traffic Signal Management": "signalWorkspace",
    "Emergency Priority": "emergencyWorkspace",
    "Vehicle Searching": "bstWorkspace",
    "Road Network": "roadWorkspace",
    "Shortest Route": "routeWorkspace"
};

document.querySelectorAll("[data-module]").forEach(button => {

    button.addEventListener("click", function () {

        const moduleName = this.dataset.module;
        const sectionId = moduleSections[moduleName];

        const section = $(sectionId);

        if (section) {
            section.scrollIntoView({
                behavior: "smooth",
                block: "start"
            });
        }

        // Load the selected module's latest data.

        switch (moduleName) {
            case "Vehicle Management":
                loadVehicles();
                break;

            case "Traffic Signal Management":
                loadSignals();
                break;

            case "Emergency Priority":
                loadEmergency();
                break;

            case "Vehicle Searching":
                loadBST();
                break;

            case "Road Network":
                loadRoads();
                break;

            case "Shortest Route":
                break;
        }
    });

});


/* =====================================
   SIDEBAR NAVIGATION
===================================== */

document.querySelectorAll(".sidebar nav a").forEach(link => {

    link.addEventListener("click", function () {
        const target = document.querySelector(this.getAttribute("href"));

        if (target) {
            target.scrollIntoView({
                behavior: "smooth",
                block: "start"
            });
        }
    });

});


/* =====================================
   INITIALIZE APPLICATION
===================================== */

async function initializeApplication() {

    displayDate();

    // Check backend connection.

    try {
        await apiRequest("/");

        console.log("Backend connected successfully.");

        showToast("Backend connected successfully!");

    } catch (error) {
        console.error("Backend connection failed:", error);

        showToast("Backend not connected. Start server.exe first.");
    }

    // Load all module data.

    await Promise.all([
        loadDashboardStats(),
        loadVehicles(),
        loadSignals(),
        loadEmergency(),
        loadBST(),
        loadRoads()
    ]);
}

document.addEventListener("DOMContentLoaded", initializeApplication);
