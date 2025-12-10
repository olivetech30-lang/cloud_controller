const apiURL = "/api/delay";

const delayDisplay = document.getElementById("delayDisplay");
const slider = document.getElementById("delaySlider");
const plusBtn = document.getElementById("plusBtn");
const minusBtn = document.getElementById("minusBtn");

let currentDelay = 1000;

function updateCloud(newDelay) {
    fetch(apiURL, {
        method: "POST",
        headers: {"Content-Type": "application/json"},
        body: JSON.stringify({ delay: newDelay })
    })
    .then(r => r.json())
    .then(data => {
        currentDelay = data.delay;
        delayDisplay.innerText = `Delay: ${currentDelay} ms`;
        slider.value = currentDelay;
    });
}

function loadInitialValue() {
    fetch(apiURL)
    .then(r => r.json())
    .then(data => {
        currentDelay = data.delay;
        delayDisplay.innerText = `Delay: ${currentDelay} ms`;
        slider.value = currentDelay;
    });
}

slider.addEventListener("input", e => {
    updateCloud(e.target.value);
});

plusBtn.addEventListener("click", () => {
    updateCloud(Math.min(5000, parseInt(currentDelay) + 200));
});

minusBtn.addEventListener("click", () => {
    updateCloud(Math.max(500, parseInt(currentDelay) - 200));
});

loadInitialValue();
