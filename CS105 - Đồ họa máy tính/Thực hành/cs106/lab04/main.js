import * as THREE from "three";

let scene;
let camera;
let renderer;
let box;

function init() {
    scene = new THREE.Scene();
    scene.fog = new THREE.FogExp2(0xffffff, 0.2);

    box = getBox(1, 1, 1);
    const plane = getPlane(20);

    box.position.y = box.geometry.parameters.height / 2;
    plane.rotation.x = Math.PI / 2;

    scene.add(box);
    scene.add(plane);

    camera = new THREE.PerspectiveCamera(45, window.innerWidth / window.innerHeight, 1, 1000);
    camera.position.set(1, 2, 5);
    camera.lookAt(new THREE.Vector3(0, 0, 0));

    renderer = new THREE.WebGLRenderer({ antialias: true });
    renderer.setSize(window.innerWidth, window.innerHeight);
    renderer.setClearColor("rgb(255,255,255)");
    document.getElementById("webgl").appendChild(renderer.domElement);

    bindEvents();
    update();
}

function bindEvents() {
    document.getElementById("rotateLeftButton").addEventListener("click", () => rotateObject("left"));
    document.getElementById("rotateRightButton").addEventListener("click", () => rotateObject("right"));
    document.getElementById("rotateUpButton").addEventListener("click", () => rotateObject("up"));
    document.getElementById("rotateDownButton").addEventListener("click", () => rotateObject("down"));

    document.getElementById("scaleIncreaseButton").addEventListener("click", () => scaleObject("increase"));
    document.getElementById("scaleDecreaseButton").addEventListener("click", () => scaleObject("decrease"));

    document.getElementById("translateLeftButton").addEventListener("click", () => translateObject("left"));
    document.getElementById("translateRightButton").addEventListener("click", () => translateObject("right"));
    document.getElementById("translateUpButton").addEventListener("click", () => translateObject("up"));
    document.getElementById("translateDownButton").addEventListener("click", () => translateObject("down"));

    document.getElementById("changeCameraButton").addEventListener("click", changeCamera);

    window.addEventListener("resize", onWindowResize);
}

function onWindowResize() {
    camera.aspect = window.innerWidth / window.innerHeight;
    camera.updateProjectionMatrix();
    renderer.setSize(window.innerWidth, window.innerHeight);
}

function getBox(w, h, d) {
    const geometry = new THREE.BoxGeometry(w, h, d);
    const material = new THREE.MeshBasicMaterial({ color: 0x00ff00 });
    return new THREE.Mesh(geometry, material);
}

function getPlane(size) {
    const geometry = new THREE.PlaneGeometry(size, size);
    const material = new THREE.MeshBasicMaterial({ color: 0xff0000, side: THREE.DoubleSide });
    return new THREE.Mesh(geometry, material);
}

function update() {
    renderer.render(scene, camera);
    requestAnimationFrame(update);
}

function rotateObject(direction) {
    const rotationSpeed = 0.05;

    switch (direction) {
        case "left":
            box.rotation.y += rotationSpeed;
            break;
        case "right":
            box.rotation.y -= rotationSpeed;
            break;
        case "up":
            box.rotation.x += rotationSpeed;
            break;
        case "down":
            box.rotation.x -= rotationSpeed;
            break;
        default:
            break;
    }
}

function scaleObject(scaleDirection) {
    const scaleSpeed = 0.1;

    if (scaleDirection === "increase") {
        box.scale.x += scaleSpeed;
        box.scale.y += scaleSpeed;
        box.scale.z += scaleSpeed;
    } else if (scaleDirection === "decrease") {
        box.scale.x = Math.max(0.2, box.scale.x - scaleSpeed);
        box.scale.y = Math.max(0.2, box.scale.y - scaleSpeed);
        box.scale.z = Math.max(0.2, box.scale.z - scaleSpeed);
    }
}

function translateObject(direction) {
    const translationSpeed = 0.1;

    switch (direction) {
        case "left":
            box.position.x -= translationSpeed;
            break;
        case "right":
            box.position.x += translationSpeed;
            break;
        case "up":
            box.position.y += translationSpeed;
            break;
        case "down":
            box.position.y -= translationSpeed;
            break;
        default:
            break;
    }
}

function parseOrFallback(value, fallback) {
    const parsed = Number.parseFloat(value);
    return Number.isFinite(parsed) ? parsed : fallback;
}

function changeCamera() {
    const cameraX = parseOrFallback(document.getElementById("cameraX").value, camera.position.x);
    const cameraY = parseOrFallback(document.getElementById("cameraY").value, camera.position.y);
    const cameraZ = parseOrFallback(document.getElementById("cameraZ").value, camera.position.z);

    const lookAtX = parseOrFallback(document.getElementById("lookAtX").value, 0);
    const lookAtY = parseOrFallback(document.getElementById("lookAtY").value, 0);
    const lookAtZ = parseOrFallback(document.getElementById("lookAtZ").value, 0);

    camera.position.set(cameraX, cameraY, cameraZ);
    camera.lookAt(new THREE.Vector3(lookAtX, lookAtY, lookAtZ));
}

init();