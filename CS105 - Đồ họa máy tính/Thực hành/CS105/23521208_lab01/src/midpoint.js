
var canvas = document.getElementById("canvas");
var context = canvas.getContext("2d");

var width = 800;
var height = 600;

var bgRgba = [255, 184, 224, 255];
var pointRgba = [0, 0, 255, 255];
var lineRgba = [0, 0, 0, 255];
var vlineRgba = [255, 0, 0, 255];

canvas.setAttribute("width", width);
canvas.setAttribute("height", height);

function MidPointPainter(context, width, height, imageData) {
    this.type = "midpoint";
    this.context = context;
    this.points = [];
    this.now = [-1, -1];
    this.width = width;
    this.height = height;

    if (imageData) {
        this.imageData = imageData;
    } else {
        this.imageData = context.createImageData(width, height);
    }

    this.getPixelIndex = function(x, y) {
        if (x < 0 || y < 0 || x > this.width || y > this.height)
            return -1;
        return (x + y * width) << 2;
    }

    this.addPoint = function(p) {
        this.points.push(p);
    }

    this.setPixel = function(x, y, rgba) {
        pixelIndex = this.getPixelIndex(x, y);
        if (pixelIndex == -1) return;
        for (var i = 0; i < 4; i++) {
            this.imageData.data[pixelIndex + i] = rgba[i];
        }
    }
    
    this.drawPoint = function(p, rgba){
        var x = p[0];
        var y = p[1];
        for (var i = -1; i <= 1; i++){
            for (var j = -1; j <= 1; j++){
                this.setPixel(x + i, y + j, rgba);
            }
        }
    }

    this.drawCircle = function(p0, p1, rgba) {
        var x0 = p0[0], y0 = p0[1];
        var x1 = p1[0], y1 = p1[1];
        var radius = Math.round(Math.sqrt(Math.pow(x1 - x0, 2) + Math.pow(y1 - y0, 2)));
        
        if (radius == 0) return;
        
        var x = radius;
        var y = 0;
        var p = 1 - radius;

        while (x >= y) {
            this.setPixel(x0 + x, y0 + y, rgba);
            this.setPixel(x0 - x, y0 + y, rgba);
            this.setPixel(x0 + x, y0 - y, rgba);
            this.setPixel(x0 - x, y0 - y, rgba);
            this.setPixel(x0 + y, y0 + x, rgba);
            this.setPixel(x0 - y, y0 + x, rgba);
            this.setPixel(x0 + y, y0 - x, rgba);
            this.setPixel(x0 - y, y0 - x, rgba);

            y++;

            if (p <= 0)
                p = p + 2 * y + 1;
            else {
                x--;
                p = p + 2 * y - 2 * x + 1;
            }
        }
    }

    this.drawBkg = function(rgba) {
        for (var i = 0; i < this.width; i++)
            for (var j = 0; j < this.height; j++)
                this.setPixel(i, j, rgba);
    }   

    this.clear = function() {
        this.points.length = 0;
        this.drawBkg(bgRgba);
        this.context.putImageData(this.imageData, 0, 0);
    }

    this.addPoint = function(p) {
        this.points.push(p);
    }

    this.draw = function(p) {
    var n = this.points.length;
    this.drawBkg(bgRgba);

    for (var i = 0; i < n; i++)
        this.drawPoint(this.points[i], pointRgba);

    for (var i = 0; i + 1 < n; i += 2) {
        this.drawCircle(this.points[i], this.points[i + 1], lineRgba);
    }

    if (n % 2 == 1 && p) {
        this.drawCircle(this.points[n - 1], p, vlineRgba);
    }

    this.context.putImageData(this.imageData, 0, 0);
}

    this.clear();
}

var painter = new MidPointPainter(context, width, height);

getPosOnCanvas = function(x, y) {
    var bbox = canvas.getBoundingClientRect();
    return [Math.floor((x - bbox.left) * (canvas.width / bbox.width) + 0.5),
            Math.floor((y - bbox.top )* (canvas.height / bbox.height) + 0.5)];
}

doMouseMove = function(e) {
    if (painter.points.length % 2 == 1) {
        var p = getPosOnCanvas(e.clientX, e.clientY);
        painter.draw(p);
    }
}
doMouseDown = function(e) {
    if (e.button != 0) return;

    var p = getPosOnCanvas(e.clientX, e.clientY);
    painter.addPoint(p);
    painter.draw(null);
}

doKeyDown = function(e) {
    var keyId = e.keyCode ? e.keyCode : e.which;
    if (keyId == 27) {
        if (painter.points.length > 0) {
            painter.draw(painter.points[painter.points.length - 1]);
        }
    }
}

doReset = function() {
    painter.clear();
}

var oldCanvas = canvas;
canvas = oldCanvas.cloneNode(true);
oldCanvas.parentNode.replaceChild(canvas, oldCanvas);

context = canvas.getContext("2d");
painter = new MidPointPainter(context, width, height);

canvas.addEventListener("mousedown", doMouseDown, true);
canvas.addEventListener("mousemove", doMouseMove, true);
window.addEventListener("keydown", doKeyDown, false);

var resetButton = document.getElementById("reset");
resetButton.removeEventListener("click", doReset, false);
resetButton.addEventListener("click", doReset, false);
