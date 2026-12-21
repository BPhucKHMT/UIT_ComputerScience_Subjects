import * as THREE from './lib/three.module.js'
import * as dat from './lib/dat.gui.module.js';
import { OrbitControls } from './lib/OrbitControls.js';

function init() {
    var scene = new THREE.Scene();
    var gui = new dat.GUI({ autoPlace: false, width: 320 });
    var uiRoot = document.getElementById('ui');
    (uiRoot || document.body).appendChild(gui.domElement);

    // initalize objects
    var sphereMaterial = getMaterial('standard', 'rgb(255, 255, 255)');
    var sphere = getSphere(sphereMaterial, 1, 24);

    var planeMaterial = getMaterial('standard', 'rgb(255, 255, 255)');
    var plane = getPlane(planeMaterial, 30);

    var lightLeft = getSpotLight(1, 'rgb(255, 220, 180)');
    var lightRight = getSpotLight(1, 'rgb(255, 220, 180)');

    // manipulate objects
    sphere.position.y = sphere.geometry.parameters.radius;
    plane.rotation.x = Math.PI/2;

    lightLeft.position.x = -5;
    lightLeft.position.y = 2;
    lightLeft.position.z = -4;

    lightRight.position.x = 5;
    lightRight.position.y = 2;
    lightRight.position.z = -4;

    // manipulate materials
    // load the cube map
    var path = 'assets/cubemap/';
    var format = '.jpg';
    var urls = [
        path + 'px' + format, path + 'nx' + format,
        path + 'py' + format, path + 'ny' + format,
        path + 'pz' + format, path + 'nz' + format
    ];
    var reflectionCube = new THREE.CubeTextureLoader().load(urls);
    reflectionCube.format = THREE.RGBAFormat;
    reflectionCube.colorSpace = THREE.SRGBColorSpace;

    scene.background = reflectionCube;

    var loader = new THREE.TextureLoader();

    // Separate texture instances per channel so we can set proper colorSpace for albedo
    // without affecting bump/roughness maps.
    function loadTex(url, useSRGB) {
        var t = loader.load(url);
        if (useSRGB) t.colorSpace = THREE.SRGBColorSpace;
        return t;
    }
    function setRepeat(texture, repeat) {
        if (!texture) return;
        texture.wrapS = THREE.RepeatWrapping;
        texture.wrapT = THREE.RepeatWrapping;
        texture.repeat.set(repeat, repeat);
    }

    var PLANE_TEXTURES = {
        Concrete: {
            map: loadTex('./assets/textures/concrete.jpg', true),
            bump: loadTex('./assets/textures/concrete.jpg', false),
            rough: loadTex('./assets/textures/concrete.jpg', false)
        },
        Checkerboard: {
            map: loadTex('./assets/textures/checkerboard.jpg', true),
            bump: loadTex('./assets/textures/checkerboard.jpg', false),
            rough: loadTex('./assets/textures/checkerboard.jpg', false)
        }
    };

    var SPHERE_TEXTURES = {
        Fingerprints: {
            map: loadTex('./assets/textures/fingerprints.jpg', true),
            bump: loadTex('./assets/textures/fingerprints.jpg', false),
            rough: loadTex('./assets/textures/fingerprints.jpg', false)
        },
        Checkerboard: {
            map: loadTex('./assets/textures/checkerboard.jpg', true),
            bump: loadTex('./assets/textures/checkerboard.jpg', false),
            rough: loadTex('./assets/textures/checkerboard.jpg', false)
        }
    };

    var params = {
        background: true,
        envIntensity: 1,
        planeTexture: 'Concrete',
        planeTiling: 15,
        sphereTexture: 'Fingerprints',
        sphereColorMap: true
    };

    planeMaterial.bumpScale = 0.01;
    planeMaterial.metalness = 0.1;
    planeMaterial.roughness = 0.7;
    planeMaterial.envMap = reflectionCube;
    planeMaterial.envMapIntensity = params.envIntensity;

    sphereMaterial.bumpScale = 0.01;
    sphereMaterial.envMap = reflectionCube;
    sphereMaterial.envMapIntensity = params.envIntensity;

    function applyPlaneTexture(name) {
        var set = PLANE_TEXTURES[name] || PLANE_TEXTURES.Concrete;
        planeMaterial.map = set.map;
        planeMaterial.bumpMap = set.bump;
        planeMaterial.roughnessMap = set.rough;
        setRepeat(set.map, params.planeTiling);
        setRepeat(set.bump, params.planeTiling);
        setRepeat(set.rough, params.planeTiling);
        planeMaterial.needsUpdate = true;
    }

    function applySphereTexture(name) {
        var set = SPHERE_TEXTURES[name] || SPHERE_TEXTURES.Fingerprints;
        sphereMaterial.map = params.sphereColorMap ? set.map : null;
        sphereMaterial.bumpMap = set.bump;
        sphereMaterial.roughnessMap = set.rough;
        sphereMaterial.needsUpdate = true;
    }

    applyPlaneTexture(params.planeTexture);
    applySphereTexture(params.sphereTexture);

    // dat.gui (more direct + select-based)
    var sceneFolder = gui.addFolder('Scene');
    sceneFolder.add(params, 'background').name('Show Background').onChange(function(v) {
        scene.background = v ? reflectionCube : null;
    });
    sceneFolder.add(params, 'envIntensity', 0, 5, 0.01).name('Env Intensity').onChange(function(v) {
        planeMaterial.envMapIntensity = v;
        sphereMaterial.envMapIntensity = v;
        planeMaterial.needsUpdate = true;
        sphereMaterial.needsUpdate = true;
    });
    sceneFolder.open();

    var texturesFolder = gui.addFolder('Textures');
    texturesFolder.add(params, 'planeTexture', Object.keys(PLANE_TEXTURES)).name('Plane Texture').onChange(function(v) {
        applyPlaneTexture(v);
    });
    texturesFolder.add(params, 'planeTiling', 1, 30, 1).name('Plane Tiling').onChange(function() {
        applyPlaneTexture(params.planeTexture);
    });
    texturesFolder.add(params, 'sphereTexture', Object.keys(SPHERE_TEXTURES)).name('Sphere Texture').onChange(function(v) {
        applySphereTexture(v);
    });
    texturesFolder.add(params, 'sphereColorMap').name('Sphere Color Map').onChange(function() {
        applySphereTexture(params.sphereTexture);
    });
    texturesFolder.open();

    var lightParams = {
        leftColor: '#' + lightLeft.color.getHexString(),
        rightColor: '#' + lightRight.color.getHexString()
    };
    var lightsFolder = gui.addFolder('Lights');
    var leftFolder = lightsFolder.addFolder('Left');
    leftFolder.add(lightLeft, 'intensity', 0, 10, 0.01).name('Intensity');
    leftFolder.addColor(lightParams, 'leftColor').name('Color').onChange(function(v) {
        lightLeft.color.set(v);
    });
    leftFolder.add(lightLeft.position, 'x', -15, 15, 0.1).name('X');
    leftFolder.add(lightLeft.position, 'y', -5, 15, 0.1).name('Y');
    leftFolder.add(lightLeft.position, 'z', -15, 15, 0.1).name('Z');

    var rightFolder = lightsFolder.addFolder('Right');
    rightFolder.add(lightRight, 'intensity', 0, 10, 0.01).name('Intensity');
    rightFolder.addColor(lightParams, 'rightColor').name('Color').onChange(function(v) {
        lightRight.color.set(v);
    });
    rightFolder.add(lightRight.position, 'x', -15, 15, 0.1).name('X');
    rightFolder.add(lightRight.position, 'y', -5, 15, 0.1).name('Y');
    rightFolder.add(lightRight.position, 'z', -15, 15, 0.1).name('Z');

    var materialsFolder = gui.addFolder('Materials');
    materialsFolder.add(sphereMaterial, 'roughness', 0, 1, 0.01).name('Sphere Roughness');
    materialsFolder.add(planeMaterial, 'roughness', 0, 1, 0.01).name('Plane Roughness');
    materialsFolder.add(sphereMaterial, 'metalness', 0, 1, 0.01).name('Sphere Metalness');
    materialsFolder.add(planeMaterial, 'metalness', 0, 1, 0.01).name('Plane Metalness');
    materialsFolder.open();

    // add objects to the scene
    scene.add(sphere);
    scene.add(plane);
    scene.add(lightLeft);
    scene.add(lightRight);

    // camera
    var camera = new THREE.PerspectiveCamera(
        45,
        window.innerWidth/window.innerHeight,
        1,
        1000
    );

    camera.position.x = 1;
    camera.position.y = 2;
    camera.position.z = 5;

    camera.lookAt(new THREE.Vector3(0, 0, 0));

    var renderer = new THREE.WebGLRenderer();
    renderer.shadowMap.enabled = true;
    renderer.setSize(window.innerWidth, window.innerHeight);
    renderer.setClearColor('rgb(120, 120, 120)');
    document.getElementById('webgl').appendChild(renderer.domElement);
    
    var controls = new OrbitControls(camera, renderer.domElement);

    update(renderer, scene, camera, controls);

    return scene;
}

function getBox(w, h, d) {
    var geometry = new THREE.BoxGeometry(w, h, d);
    var material = new THREE.MeshPhongMaterial({
        color: 'rgb(120, 120, 120)'
    });
    var mesh = new THREE.Mesh(
        geometry,
        material
    );
    mesh.castShadow = true;

    return mesh;
}

function getSphere(material, size, segments) {
    var geometry = new THREE.SphereGeometry(size, segments, segments);
    var obj = new THREE.Mesh(geometry, material);
    obj.castShadow = true;

    return obj;
}

function getMaterial(type, color) {
    var selectedMaterial;
    var materialOptions = {
        color: color == undefined ? 'rgb(255, 255, 255)' : color,
    };

    switch (type) {
        case 'basic':
            selectedMaterial = new THREE.MeshBasicMaterial(materialOptions);
            break;
        case 'lambert':
            selectedMaterial = new THREE.MeshLambertMaterial(materialOptions);
            break;
        case 'phong':
            selectedMaterial = new THREE.MeshPhongMaterial(materialOptions);
            break;
        case 'standard':
            selectedMaterial = new THREE.MeshStandardMaterial(materialOptions);
            break;
        default:
            selectedMaterial = new THREE.MeshBasicMaterial(materialOptions);
            break;
    }

    return selectedMaterial;
}

function getSpotLight(intensity, color) {
    color = color === undefined ? 'rgb(255, 255, 255)' : color;
    var light = new THREE.SpotLight(color, intensity);
    light.castShadow = true;
    light.penumbra = 0.5;

    //Set up shadow properties for the light
    light.shadow.mapSize.width = 2048;
    light.shadow.mapSize.height = 2048;
    light.shadow.bias = 0.001;

    return light;
}

function getPlane(material, size) {
    var geometry = new THREE.PlaneGeometry(size, size);
    material.side = THREE.DoubleSide;
    var obj = new THREE.Mesh(geometry, material);
    obj.receiveShadow = true;

    return obj;
}

function getPointLight(intensity) {
    var light = new THREE.PointLight(0xffffff, intensity);
    light.castShadow = true;

    return light;
}

function update(renderer, scene, camera, controls) {
    renderer.render(
        scene,
        camera
    );

    controls.update();

    requestAnimationFrame(function() {
        update(renderer, scene, camera, controls);
    })
}

var scene = init();