"use strict";

const groupPattern = /^М3О-[0-9]{3}БВ-[0-9]{2}$/u;
const phonePattern = /^\+7 \([0-9]{3}\) [0-9]{3}-[0-9]{2}-[0-9]{2}$/;
const emailPattern = /^[^\s@]+@[^\s@]+\.[^\s@]+$/;
const datePattern = /^[0-9]{4}-[0-9]{2}-[0-9]{2}$/;
const uriPattern = /^(https?):\/\/([a-z0-9.-]+)(?::([0-9]+))?(\/[^?#\s]*)?(\?[^#\s]*)?(#[^\s]*)?$/i;
const exampleGroup = "М3О-304БВ-26";
const encodedGroup = encodeURIComponent(exampleGroup);
const exampleUri = `https://example.org:8443/api/v1/student-profile?id=304&group=${encodedGroup}#results`;

function dateError(value) {
  if (!datePattern.test(value)) return "Дата должна быть в формате YYYY-MM-DD.";
  const date = new Date(`${value}T00:00:00Z`);
  if (value.startsWith("0000") || Number.isNaN(date.valueOf()) || date.toISOString().slice(0, 10) !== value) {
    return "Такой календарной даты нет.";
  }
  return "";
}

function parseUri(value) {
  if (!/^https?:\/\/[^\s/\\?#]/i.test(value) || /[\s\\]|%(?![\da-f]{2})/i.test(value)) {
    throw new Error("Укажи абсолютный HTTP(S) URI. После % нужны две цифры или буквы A–F.");
  }
  return new URL(value);
}

function formatParts(parts) {
  const labels = ["Схема", "Хост", "Порт", "Путь", "Запрос", "Фрагмент"];
  return labels.map((label, index) => `${label}: ${parts[index] || "—"}`).join("\n");
}

function showUri(value, url) {
  const match = uriPattern.exec(value);
  const regexParts = match ? formatParts(match.slice(1)) : "Этот адрес вне учебного шаблона.";
  const urlParts = formatParts([
    url.protocol.slice(0, -1), url.hostname, url.port, url.pathname, url.search, url.hash,
  ]);
  const parameters = Array.from(url.searchParams, ([key, val]) => `${key} = ${val}`).join("\n");
  document.querySelector("#uri-parts").textContent =
    `Учебный regex\n${regexParts}\n\nПарсер URL\n${urlParts}` +
    (parameters ? `\n\nПараметры после декодирования\n${parameters}` : "");
}

const form = document.querySelector("#student-form");
const fields = form.elements;
fields.uri.value = exampleUri;
showUri(exampleUri, parseUri(exampleUri));
document.querySelector("#encoded-group").textContent =
  [exampleGroup, encodedGroup, decodeURIComponent(encodedGroup)].join("\n");

form.addEventListener("submit", (event) => {
  event.preventDefault();
  const errors = [];

  function check(name, message) {
    if (message) {
      fields[name].setAttribute("aria-invalid", "true");
      errors.push(message);
    } else {
      fields[name].removeAttribute("aria-invalid");
    }
  }

  check("fullName", fields.fullName.value.trim() ? "" : "Заполни ФИО.");
  check("group", groupPattern.test(fields.group.value) ? "" : "Группа должна быть вида М3О-304БВ-26 с кириллицей.");
  check("phone", phonePattern.test(fields.phone.value) ? "" : "Телефон должен быть вида +7 (999) 123-45-67.");
  check("email", emailPattern.test(fields.email.value) ? "" : "Укажи e-mail вида student@example.org.");
  check("date", dateError(fields.date.value));

  try {
    const value = fields.uri.value;
    showUri(value, parseUri(value));
    check("uri", "");
  } catch (error) {
    document.querySelector("#uri-parts").textContent = "Проверь URI и нажми кнопку ещё раз.";
    check("uri", error instanceof TypeError ? "Проверь хост и порт в URI." : error.message);
  }

  document.querySelector("#feedback").textContent = errors.length ? errors.join(" ") : "Все поля прошли проверку.";
});
