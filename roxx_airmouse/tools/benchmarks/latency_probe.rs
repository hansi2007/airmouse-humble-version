// Standalone DDS / callback jitter probe (compile with rustc)
use std::time::Instant;
fn main() {
    let t0 = Instant::now();
    let mut acc: u64 = 0;
    for i in 0..10_000 { acc = acc.wrapping_add(i); }
    println!("ROXX latency probe baseline: {} ns (acc={})", t0.elapsed().as_nanos(), acc);
}
