use std::fs::{File, OpenOptions};
use std::io::Write;

pub struct BlackboxLogger {
    file: File,
}

impl BlackboxLogger {
    pub fn open(path: &str) -> std::io::Result<Self> {
        let file = OpenOptions::new().create(true).append(true).open(path)?;
        Ok(Self { file })
    }

    pub fn write_event(&mut self, ts_ms: u64, state: &str, note: &str) -> std::io::Result<()> {
        writeln!(self.file, "{},{},{}", ts_ms, state, note)
    }
}
