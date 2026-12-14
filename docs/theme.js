function applyTheme(theme) {
    const btn = document.getElementById('theme-toggle');
    if (theme === 'light') {
        document.documentElement.setAttribute('data-theme', 'light');
        if (btn) btn.textContent = 'Dark Theme';
    } else {
        document.documentElement.removeAttribute('data-theme');
        if (btn) btn.textContent = 'Light Theme';
    }
    localStorage.setItem('mpsa_theme', theme);
}

function toggleTheme() {
    const current = document.documentElement.getAttribute('data-theme');
    applyTheme(current === 'light' ? 'dark' : 'light');
}

document.addEventListener('DOMContentLoaded', () => {
    const savedTheme = localStorage.getItem('mpsa_theme') || 'dark';
    applyTheme(savedTheme);
});
