import {AnimationMixer, LoopOnce} from 'three';

export class Playback {
  constructor(model, clips, metadata) {
    this.mixer = new AnimationMixer(model);
    this.clips = clips;
    this.fps = metadata?.fps ?? 30;
    this.frames = clips.map(clip => Math.round(clip.duration * this.fps) + 1);
    this.loop = true;
    this.playing = false;
    this.index = -1;
    this.action = null;
    this.elapsed = 0;
    this.frame = 0;
  }
  get count() {
    return this.frames[this.index] ?? 0;
  }
  select(index, autoplay) {
    this.mixer.stopAllAction();
    this.index = index;
    this.action = null;
    this.playing = false;
    this.elapsed = 0;
    this.frame = 0;
    if (index < 0) return;
    this.action = this.mixer.clipAction(this.clips[index]);
    this.action.reset().setLoop(LoopOnce, 1).play();
    this.action.clampWhenFinished = true;
    this.action.paused = true;
    this.sample(0);
    if (autoplay) this.play();
  }
  sample(frame) {
    // Evaluate exact source samples, including the final key of a looping clip.
    this.frame = frame;
    this.action.time = Math.min(frame / this.fps, this.action.getClip().duration);
    this.mixer.update(0);
  }
  play() {
    if (!this.action) this.select(0, false);
    if (this.elapsed >= this.count) this.stop();
    this.lastTime = performance.now();
    this.playing = true;
  }
  pause() {
    this.playing = false;
  }
  stop() {
    if (!this.action) this.select(0, false);
    this.pause();
    this.elapsed = 0;
    this.sample(0);
  }
  tick(now) {
    if (!this.playing) return false;
    this.elapsed += Math.max(0, now - this.lastTime) * this.fps / 1000;
    this.lastTime = now;
    if (this.elapsed >= this.count) {
      if (this.loop) this.elapsed %= this.count;
      else {
        this.elapsed = this.count;
        this.pause();
      }
    }
    const next = Math.min(this.count - 1, Math.floor(this.elapsed));
    if (next === this.frame) return !this.playing;
    this.sample(next);
    return true;
  }
  dispose() {
    this.mixer.stopAllAction();
    this.mixer.uncacheRoot(this.mixer.getRoot());
  }
}
