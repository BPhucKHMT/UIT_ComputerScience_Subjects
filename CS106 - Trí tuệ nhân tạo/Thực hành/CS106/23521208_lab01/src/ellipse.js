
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

function MidPointEllipsePainter(context, width, height, imageData) {
    this.type = "ellipse";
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

    this.plotEllipsePoints = function(xc, yc, x, y, rgba) {
        this.setPixel(xc + x, yc + y, rgba);
        this.setPixel(xc - x, yc + y, rgba);
        this.setPixel(xc + x, yc - y, rgba);
        this.setPixel(xc - x, yc - y, rgba);
    }

    this.drawEllipse = function(p0, p1, rgba) {
        var xc = p0[0], yc = p0[1];
        var x1 = p1[0], y1 = p1[1];
        
        var rx = Math.abs(x1 - xc);
        var ry = Math.abs(y1 - yc);
        
        if (rx == 0 || ry == 0) return;
        
        var x = 0;
        var y = ry;
        var rx2 = rx * rx;
        var ry2 = ry * ry;
        var twoRx2 = 2 * rx2;
        var twoRy2 = 2 * ry2;
        
        var p1 = ry2 - (rx2 * ry) + (0.25 * rx2);
        var px = 0;
        var py = twoRx2 * y;
        
        this.plotEllipsePoints(xc, yc, x, y, rgba);
        
        while (px < py) {
            x++;
            px += twoRy2;
            if (p1 < 0) {
                p1 += ry2 + px;
            } else {
                y--;
                py -= twoRx2;
                p1 += ry2 + px - py;
            }
            this.plotEllipsePoints(xc, yc, x, y, rgba);
        }
        
        var p2 = ry2 * (x + 0.5) * (x + 0.5) + rx2 * (y - 1) * (y - 1) - rx2 * ry2;
        
        while (y > 0) {
            y--;
            py -= twoRx2;
            if (p2 > 0) {
                p2 += rx2 - py;
            } else {
                x++;
                px += twoRy2;
                p2 += rx2 - py + px;
            }
            this.plotEllipsePoints(xc, yc, x, y, rgba);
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

    this.draw = function(p) {
        var n = this.points.length;
        this.drawBkg(bgRgba);

        for (var i = 0; i < n; i++)
            this.drawPoint(this.points[i], pointRgba);

        for (var i = 0; i + 1 < n; i += 2) {
            this.drawEllipse(this.points[i], this.points[i + 1], lineRgba);
        }

        if (n % 2 == 1 && p) {
            this.drawEllipse(this.points[n - 1], p, vlineRgba);
        }

        this.context.putImageData(this.imageData, 0, 0);
    }

    this.clear();
}

var painter = new MidPointEllipsePainter(context, width, height);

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
painter = new MidPointEllipsePainter(context, width, height);

canvas.addEventListener("mousedown", doMouseDown, true);
canvas.addEventListener("mousemove", doMouseMove, true);
window.addEventListener("keydown", doKeyDown, false);

var resetButton = document.getElementById("reset");
resetButton.removeEventListener("click", doReset, false);
resetButton.addEventListener("click", doReset, false);
