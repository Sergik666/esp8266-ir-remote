const status = document.getElementById("status");
const buttons = document.querySelectorAll("[data-command]");

async function sendCommand(command) {
    try {
        const response = await fetch(`/api/send/${command}`, {
            method: "POST"
        });

        if (!response.ok) {
            throw new Error("Request failed");
        }

        status.textContent = `Sent: ${command}`;
        status.style.color = "#22c55e";
    } catch (error) {
        status.textContent = "Connection error";
        status.style.color = "#ef4444";
    }
}

buttons.forEach(button => {
    button.addEventListener("click", async () => {
        button.disabled = true;

        try {
            await sendCommand(button.dataset.command);
        } finally {
            button.disabled = false;
        }
    });
});

async function init() {
    try {
        const response = await fetch("/api/commands");

        if (!response.ok) {
            throw new Error("Request failed");
        }

        status.textContent = "Connected";
        status.style.color = "#22c55e";
    } catch (error) {
        status.textContent = "Disconnected";
        status.style.color = "#ef4444";
    }
}

init();