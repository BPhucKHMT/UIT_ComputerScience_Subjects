import * as THREE from "three";

let scene, camera, renderer, box;

function init() {
    scene = new THREE.Scene();
    scene.fog = new THREE.FogExp2(0xffffff, 0.2);

    box = getBox(1, 1, 1);
    var plane = getPlane(20);

    box.position.y = 0.5;
    plane.rotation.x = -Math.PI / 2;

    scene.add(box);
    scene.add(plane);

    camera = new THREE.PerspectiveCamera(45, window.innerWidth / window.innerHeight, 1, 1000);
    camera.position.set(1, 2, 5);
    camera.lookAt(0, 0, 0);

    renderer = new THREE.WebGLRenderer({ antialias: true });
    renderer.setSize(window.innerWidth, window.innerHeight);
    renderer.setClearColor("rgb(255,255,255)");
    document.getElementById("webgl").appendChild(renderer.domElement);

    setupEvents();
    animate();
}

function setupEvents() {
    document.getElementById("rotateLeftButton").onclick = function() { box.rotation.y += 0.05; };
    document.getElementById("rotateRightButton").onclick = function() { box.rotation.y -= 0.05; };
    document.getElementById("rotateUpButton").onclick = function() { box.rotation.x += 0.05; };
    document.getElementById("rotateDownButton").onclick = function() { box.rotation.x -= 0.05; };

    document.getElementById("scaleIncreaseButton").onclick = function() { box.scale.x += 0.1; box.scale.y += 0.1; box.scale.z += 0.1; };
    document.getElementById("scaleDecreaseButton").onclick = function() { box.scale.x -= 0.1; box.scale.y -= 0.1; box.scale.z -= 0.1; };

    document.getElementById("translateLeftButton").onclick = function() { box.position.x -= 0.1; };
    document.getElementById("translateRightButton").onclick = function() { box.position.x += 0.1; };
    document.getElementById("translateUpButton").onclick = function() { box.position.y += 0.1; };
    document.getElementById("translateDownButton").onclick = function() { box.position.y -= 0.1; };

    document.getElementById("changeCameraButton").onclick = function() {
        var x = document.getElementById("cameraX").value;
        var y = document.getElementById("cameraY").value;
        var z = document.getElementById("cameraZ").value;
        var lx = document.getElementById("lookAtX").value;
        var ly = document.getElementById("lookAtY").value;
        var lz = document.getElementById("lookAtZ").value;

        if (x) camera.position.x = x;
        if (y) camera.position.y = y;
        if (z) camera.position.z = z;
        if (lx || ly || lz) camera.lookAt(new THREE.Vector3(lx, ly, lz));
    };

    window.onresize = function() {
        camera.aspect = window.innerWidth / window.innerHeight;
        camera.updateProjectionMatrix();
        renderer.setSize(window.innerWidth, window.innerHeight);
    };
}

function getBox(w, h, d) {
    return new THREE.Mesh(
        new THREE.BoxGeometry(w, h, d),
        new THREE.MeshBasicMaterial({ color: 0x00ff00 })
    );
}

function getPlane(size) {
    return new THREE.Mesh(
        new THREE.PlaneGeometry(size, size),
        new THREE.MeshBasicMaterial({ color: 0xff0000, side: THREE.DoubleSide })
    );
}

function animate() {
    renderer.render(scene, camera);
    requestAnimationFrame(animate);
}

init();

