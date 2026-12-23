import * as THREE from "three";

function init(){
    var scence = new THREE.Scene();
    
    var box = getBox(1,1,1);
    var plane = getPlane(4);

    box.position.y = box.geometry.parameters.height/2;
    plane.rotation.x = Math.PI/2;

    scence.add(box);
    scence.add(plane);

    var camera = new THREE.PerspectiveCamera(45, window.innerWidth/window.innerHeight, 1, 1000);

    camera.position.x = 1;
    camera.position.y = 2;
    camera.position.z = 5;

    camera.lookAt(new THREE.Vector3(0,0,0));

    var renderer = new THREE.WebGLRenderer();
    renderer.setSize(window.innerWidth, window.innerHeight);
    document.getElementById("webgl").appendChild(renderer.domElement);
    renderer.render(scence, camera);
}

function getBox(w,h,d){
    var geometry = new THREE.BoxGeometry(w,h,d);
    var material = new THREE.MeshBasicMaterial({color: 0x00ff00});
    var box = new THREE.Mesh(geometry, material);
    return box;
}

function getPlane(size){
    var geometry = new THREE.PlaneGeometry(size, size);
    var material = new THREE.MeshBasicMaterial({color: 0xff0000, side: THREE.DoubleSide});
    var plane = new THREE.Mesh(geometry, material);
    return plane;
}


window.onload = init;