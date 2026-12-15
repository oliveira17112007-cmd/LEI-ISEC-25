import React from "react";
import { createRoot } from "react-dom/client";

function LinguagensScript() {
  return <h1>Linguagens Script!</h1>;
}

const containerRoot = document.getElementById("root");
const root = createRoot(containerRoot);

root.render(
  <React.StrictMode>
    <LinguagensScript />
  </React.StrictMode>,
);
