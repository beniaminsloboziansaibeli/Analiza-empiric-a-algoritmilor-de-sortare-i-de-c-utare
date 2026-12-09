const ASSET_ROOT = "";
const MODEL_LIBRARY = [
  {
    id: "submarine",
    folder: "SUBMARINE",
    obj: "SUBMARINE.obj",
    mtl: "SUBMARINE.mtl",
    role: "hero",
    scale: 2.8,
    spinSpeed: 0.0035,
    bobAmplitude: 7,
    bobSpeed: 0.012,
    yawOffset: Math.PI * 0.5,
    pitchOffset: 0,
    rollOffset: Math.PI,
    basePosition: [0, -15, 0],
    fallbackTextures: ["New Project.jpg", "Metal_Steel_Textured_White.jpg"],
  },
  {
    id: "fish",
    folder: "ImageToStl.com_グループ_1",
    obj: "fish.obj",
    mtl: "fish.mtl",
    role: "swimmer",
    scale: 0.7,
    spinSpeed: 0.0,
    bobAmplitude: 4,
    bobSpeed: 0.022,
    yawOffset: -Math.PI * 0.5,
    pitchOffset: 0,
    rollOffset: 0,
    basePosition: [-220, -55, -120],
    fallbackTextures: [],
    tint: [210, 220, 235],
  },
  {
    id: "algae",
    folder: "algae+for+Aquarium",
    obj: "algae+for+Aquarium.obj",
    mtl: "algae+for+Aquarium.mtl",
    role: "environment",
    scale: 3.6,
    spinSpeed: 0.0,
    bobAmplitude: 2.5,
    bobSpeed: 0.015,
    yawOffset: 0,
    pitchOffset: 0,
    rollOffset: Math.PI,
    basePosition: [-285, 55, 120],
    fallbackTextures: ["Abyssal Chunk 2_ABYSSAL_SEAWEED_05.png", "Abyssal Chunk 2_ABYSSAL_CORAL_TEX.png"],
  },
  {
    id: "pillowsStones",
    folder: "Pillows+Stones",
    obj: "Pillows+Stones.obj",
    mtl: "Pillows+Stones.mtl",
    role: "environment",
    scale: 1.4,
    spinSpeed: 0.0,
    bobAmplitude: 1.4,
    bobSpeed: 0.01,
    yawOffset: 0,
    pitchOffset: 0,
    rollOffset: 0,
    basePosition: [210, 95, -150],
    fallbackTextures: ["a3dd.ru_stones_cloth0.jpg", "a3dd.ru_stones_cloth.jpg"],
  },
  {
    id: "boxSmall",
    folder: "box",
    obj: "box.obj",
    mtl: "box.mtl",
    role: "debris",
    scale: 0.6,
    spinSpeed: 0.0012,
    bobAmplitude: 2.0,
    bobSpeed: 0.007,
    yawOffset: 0,
    pitchOffset: 0,
    rollOffset: 0,
    basePosition: [305, 96, -112],
    fallbackTextures: ["130871.jpg"],
  },
  {
    id: "boxCrate",
    folder: "Dorchester3D.com_box",
    obj: "box.obj",
    mtl: "box.mtl",
    role: "debris",
    scale: 0.525,
    spinSpeed: 0.0011,
    bobAmplitude: 2.4,
    bobSpeed: 0.008,
    yawOffset: 0,
    pitchOffset: 0,
    rollOffset: 0,
    basePosition: [112, 96, -202],
    fallbackTextures: [],
  },
];

let loadedModels = [];
let floorColor = [10, 62, 78];

function preload() {
  loadedModels = MODEL_LIBRARY.map((asset) => {
    const folderPath = `${ASSET_ROOT}${asset.folder}`;
    const objPath = encodeURI(`${folderPath}/${asset.obj}`);
    const mtlPath = encodeURI(`${folderPath}/${asset.mtl}`);

    const materialMaps = parseMaterialMaps(loadStrings(mtlPath));
    const fallbackPaths = asset.fallbackTextures.map((fileName) =>
      encodeURI(`${folderPath}/${fileName}`)
    );
    const texturePath = materialMaps[0] || fallbackPaths[0] || null;
    const textureImage = texturePath ? loadImage(texturePath) : null;
    const modelData = loadModel(objPath, true);

    return {
      ...asset,
      folderPath,
      texturePath,
      textureImage,
      modelData,
      materialMaps,
    };
  });
}

function setup() {
  createCanvas(windowWidth, windowHeight, WEBGL);
  textureMode(NORMAL);
  noStroke();
  perspective(PI / 3.5, width / height, 5, 5000);
  camera(0, -110, 820, 0, -35, 0, 0, 1, 0);
}

function draw() {
  const time = millis() * 0.001;

  background(6, 38, 58);
  orbitControl(1.0, 1.0, 0.12);

  drawSeaFloor(time);
  drawLoadedModels(time);
}

function drawSeaFloor(time) {
  ambientLight(20, 36, 52);
  pointLight(100, 160, 220, -260, -220, 240);
  pointLight(35, 70, 110, 220, -80, -140);
  directionalLight(140, 200, 240, -0.35, 0.65, -0.4);

  push();
  translate(0, 145, 0);
  ambientMaterial(8, 42, 48);
  rotateX(HALF_PI);
  plane(3000, 2200, 1, 1);
  pop();
}

function drawLoadedModels(time) {
  loadedModels.forEach((asset, index) => {
    const placement = getPlacementForAsset(asset, index, time);
    push();
    translate(placement.x, placement.y, placement.z);
    rotateY(placement.yaw);
    rotateX(placement.pitch);
    rotateZ(placement.roll);
    scale(placement.scaleFactor);

    if (asset.textureImage) {
      texture(asset.textureImage);
      shininess(asset.role === "hero" ? 56 : 24);
    } else if (asset.tint) {
      ambientMaterial(asset.tint[0], asset.tint[1], asset.tint[2]);
      specularMaterial(220, 230, 240);
      shininess(asset.role === "hero" ? 65 : 18);
    } else {
      ambientMaterial(170, 190, 200);
      specularMaterial(asset.role === "debris" ? 120 : 90, 130, 140);
      shininess(asset.role === "hero" ? 70 : asset.role === "debris" ? 22 : 12);
    }

    model(asset.modelData);
    pop();
  });
}

function getPlacementForAsset(asset, index, time) {
  const [baseX, baseY, baseZ] = asset.basePosition;
  const bob = Math.sin(time * asset.bobSpeed + index) * asset.bobAmplitude;
  const sway = Math.cos(time * asset.bobSpeed * 0.7 + index * 0.9) * asset.bobAmplitude * 0.35;
  const yaw = asset.yawOffset + time * asset.spinSpeed + sway * 0.002;
  const pitch = asset.pitchOffset + Math.sin(time * 0.25 + index) * 0.03;
  const roll = asset.rollOffset + Math.cos(time * 0.18 + index) * 0.02;
  const scaleFactor = asset.scale * (1 + Math.sin(time * 0.2 + index) * 0.02);

  if (asset.role === "hero") {
    return {
      x: baseX + Math.sin(time * 0.23) * 12,
      y: baseY + bob,
      z: baseZ + Math.cos(time * 0.21) * 18,
      yaw: yaw + Math.sin(time * 0.34) * 0.08,
      pitch,
      roll: roll + Math.sin(time * 0.28) * 0.04,
      scaleFactor,
    };
  }

  if (asset.id === "fish") {
    const orbit = time * 0.7;
    return {
      x: -150 + Math.cos(orbit * 0.8) * 160,
      y: -72 + Math.sin(orbit * 1.4) * 12,
      z: -120 + Math.sin(orbit * 0.8) * 90,
      yaw: -orbit + HALF_PI,
      pitch: 0,
      roll: 0,
      scaleFactor,
    };
  }

  return {
    x: baseX + Math.sin(time * 0.12 + index) * 10,
    y: baseY + bob,
    z: baseZ + Math.cos(time * 0.13 + index) * 10,
    yaw,
    pitch,
    roll,
    scaleFactor,
  };
}

function parseMaterialMaps(mtlLines) {
  if (!mtlLines) {
    return [];
  }

  const maps = [];
  for (const line of mtlLines) {
    const trimmed = line.trim();
    if (trimmed.startsWith("map_Kd ")) {
      const fileName = trimmed.slice(7).trim();
      if (fileName.length > 0) {
        maps.push(fileName);
      }
    }
  }
  return maps;
}

function windowResized() {
  resizeCanvas(windowWidth, windowHeight);
  perspective(PI / 3.5, width / height, 5, 5000);
}
