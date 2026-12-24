<!-- maze:start (written by me.cpp) -->
<img src="maze/board-6.svg" width="100%" alt="A Pac-Man maze whose walls spell TIMUR, drawn as if an object detector were watching it. Pac-Man is labelled timur, two bugs chase him, and five of my projects are pickups.">

<p align="center">
<a href="https://github.com/madomilov/madomilov/issues/new?title=move%3A+left&body=Press+Create+and+the+maze+does+the+rest."><img src="maze/keys/left.svg" height="44" alt="Move left"></a>
<a href="https://github.com/madomilov/madomilov/issues/new?title=move%3A+up&body=Press+Create+and+the+maze+does+the+rest."><img src="maze/keys/up.svg" height="44" alt="Move up"></a>
<a href="https://github.com/madomilov/madomilov/issues/new?title=move%3A+right&body=Press+Create+and+the+maze+does+the+rest."><img src="maze/keys/right.svg" height="44" alt="Move right"></a>
</p>

<p align="center">Pick a direction, press Create on the issue it opens, and come back in a minute.<br>Last move: down, by <a href="https://github.com/madomilov">@madomilov</a>. Best score: 37, by <a href="me.cpp">me.cpp</a>.</p>
<!-- maze:end -->

## Hi, I'm Timur

I'm a second-year computer engineering student at the University of Lleida. I build computer vision, wearable hardware and touch interfaces, mostly in Python and C++. I speak Russian, Tajik, Spanish, Catalan and English.

[Portfolio](https://madomilov.github.io) · [LinkedIn](https://www.linkedin.com/in/timur-madomilov-rizoeva/) · [Hackster](https://www.hackster.io/madomilovtimur)

## The five projects in the maze

<table>
<tr>
<td width="76"><img src="maze/art/bike.svg" width="52" alt=""></td>
<td><b><a href="https://madomilov.github.io/#street">Bike counter</a></b><br>At CycleZen in Barcelona I led development of a real-time system that finds and tracks bikes in bike lanes with YOLO. It processed 100 hours of footage at 96% accuracy, and I presented it at 4YFN, Mobile World Congress, in March 2026.</td>
</tr>
<tr>
<td><img src="maze/art/ring.svg" width="52" alt=""></td>
<td><b><a href="https://www.hackster.io/madomilovtimur">Ring mouse</a></b><br>A mouse you wear on your finger. My firmware on an ESP32 reads motion from an IMU over I²C and sends it to the computer over Bluetooth.</td>
</tr>
<tr>
<td><img src="maze/art/voxels.svg" width="52" alt=""></td>
<td><b><a href="https://github.com/madomilov/H-LleidaHack-2025-InGroup">Camera to voxels</a></b><br>Turns live camera feeds into 3D voxel objects inside Godot. It won the University of Lleida hackathon in November 2025.</td>
</tr>
<tr>
<td><img src="maze/art/panel.svg" width="52" alt=""></td>
<td><b><a href="https://madomilov.github.io/#panel">Touch panels</a></b><br>At Electroso I designed and programmed Crestron panels for 6 home-automation and commercial installations, then tested them before handover.</td>
</tr>
<tr>
<td><img src="maze/art/trophy.svg" width="52" alt=""></td>
<td><b><a href="https://madomilov.github.io/#print">Hackathon trophies</a></b><br>I modelled the 3D-printed trophies for LleidaHack ’26, from the first shape to print-ready files.</td>
</tr>
</table>

## More things that react to you

- **[madomilov.github.io](https://madomilov.github.io)** is a small room above a bike lane. Each project is an object in it, and each object works.
- **[Vision tracking multiscreen portfolio](https://madomilov.github.io/vision-tracking-multiscreen-portfolio/)** turns every browser window into a hole cut into the same room. Turn on your camera and the view follows your head. ([code](https://github.com/madomilov/vision-tracking-multiscreen-portfolio))

## How the maze works

My old README was a C++ class with no `main()`, so it never ran. This one does. Your issue starts a GitHub Action that compiles [`me.cpp`](me.cpp), plays your move, draws the board as an SVG and commits it here. It needs nothing beyond the standard library, and the score is kept like this:

```cpp
if (here == '.') {
    g.c++;
    r.ate++;
}
```

`segfault` runs straight at him. `off-by-one` heads for where he was one move ago. Picking up a project scares them both for a few moves. The labels are drawn in Hershey Simplex, the font `cv2.putText` uses.
