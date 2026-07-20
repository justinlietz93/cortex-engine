use alloc::vec::Vec;

use crate::{CoreError, Primitive};

#[derive(Clone, Debug, Eq, PartialEq)]
pub struct PrimitiveWord {
    bytes: Vec<u8>,
    length: usize,
}

impl PrimitiveWord {
    #[must_use]
    pub const fn empty() -> Self {
        Self {
            bytes: Vec::new(),
            length: 0,
        }
    }

    #[must_use]
    pub const fn len(&self) -> usize {
        self.length
    }

    #[must_use]
    pub const fn is_empty(&self) -> bool {
        self.length == 0
    }

    #[must_use]
    pub fn packed_bytes(&self) -> &[u8] {
        &self.bytes
    }

    pub fn primitive(&self, index: usize) -> Result<Primitive, CoreError> {
        if index >= self.length {
            return Err(CoreError::InvalidWord);
        }
        let byte = self.bytes[index >> 2];
        let shift = 2 * (index & 3);
        Primitive::from_code((byte >> shift) & 3).ok_or(CoreError::InvalidWord)
    }

    pub fn try_ascii_bytes(&self) -> Result<Vec<u8>, CoreError> {
        let mut output = Vec::new();
        output
            .try_reserve_exact(self.length)
            .map_err(|_| CoreError::Allocation)?;
        for index in 0..self.length {
            output.push(self.primitive(index)?.ascii());
        }
        Ok(output)
    }

    pub(crate) fn try_clone(&self) -> Result<Self, CoreError> {
        let mut bytes = Vec::new();
        bytes
            .try_reserve_exact(self.bytes.len())
            .map_err(|_| CoreError::Allocation)?;
        bytes.extend_from_slice(&self.bytes);
        Ok(Self {
            bytes,
            length: self.length,
        })
    }

    pub(crate) fn from_packed(bytes: Vec<u8>, length: usize) -> Result<Self, CoreError> {
        let word = Self { bytes, length };
        word.validate()?;
        Ok(word)
    }

    pub(crate) fn try_appended(&self, primitive: Primitive) -> Result<Self, CoreError> {
        let mut next = self.try_clone()?;
        let byte_index = next.length >> 2;
        let shift = 2 * (next.length & 3);
        if byte_index == next.bytes.len() {
            next.bytes
                .try_reserve_exact(1)
                .map_err(|_| CoreError::Allocation)?;
            next.bytes.push(0);
        }
        let mask = 3_u8 << shift;
        if next.bytes[byte_index] & mask != 0 {
            return Err(CoreError::InvalidWord);
        }
        next.bytes[byte_index] |= primitive.code() << shift;
        next.length = next
            .length
            .checked_add(1)
            .ok_or(CoreError::SizeOverflow)?;
        Ok(next)
    }

    pub(crate) fn validate(&self) -> Result<(), CoreError> {
        let expected_bytes = self
            .length
            .checked_add(3)
            .ok_or(CoreError::SizeOverflow)?
            / 4;
        if self.bytes.len() != expected_bytes {
            return Err(CoreError::InvalidWord);
        }
        for index in 0..self.length {
            self.primitive(index)?;
        }
        if let Some(last) = self.bytes.last().copied() {
            let live_slots = self.length & 3;
            if live_slots != 0 {
                let live_mask = (1_u16 << (2 * live_slots)) - 1;
                if u16::from(last) & !live_mask != 0 {
                    return Err(CoreError::InvalidWord);
                }
            }
        }
        Ok(())
    }
}

#[cfg(test)]
mod tests {
    use super::PrimitiveWord;
    use crate::Primitive;

    #[test]
    fn cp4_packing_is_retained_exactly() {
        let mut word = PrimitiveWord::empty();
        for &primitive in b"BQQBBBQBQBBQBBL" {
            let selected = match primitive {
                b'B' => Primitive::B,
                b'Q' => Primitive::Q,
                b'L' => Primitive::L,
                _ => unreachable!(),
            };
            word = word.try_appended(selected).unwrap();
        }
        assert_eq!(word.packed_bytes(), [0x69, 0x65, 0x96, 0x35]);
        assert_eq!(word.try_ascii_bytes().unwrap(), b"BQQBBBQBQBBQBBL");
        word.validate().unwrap();
    }
}
